#include "zynq_qspi.h"

#include <stddef.h>

#include "zynq_cache.h"
#include "zynq_common.h"
#include "regs/base.h"
#include "regs/qspi.h"
#include "regs/slcr.h"

#define QSPI_CMD_WREN      (0x06U)
#define QSPI_CMD_RDSR      (0x05U)
#define QSPI_CMD_RDID      (0x9FU)
#define QSPI_CMD_PP        (0x02U)
#define QSPI_CMD_SE_4K     (0x20U)
#define QSPI_CMD_BE_64K    (0xD8U)

#define QSPI_SR_WIP        (0x01U)

#define QSPI_IO_PRESC_DIV8 (2U) /* IO PLL/5 = 200 MHz -> 25 MHz direct sample */
#define QSPI_BURST_WORDS   (32U)
#define QSPI_FIFO_POLL     (1000000U)
#define QSPI_WIP_POLL      (1000000U)
#define QSPI_WIP_LOOPS     (2000U)

#define QSPI_RUN_IN_OCM __attribute__((section(".fast"), noinline))
#define QSPI_INLINE     static inline __attribute__((always_inline))

#define QSPI_STEP_WREN (1)
#define QSPI_STEP_CMD  (2)
#define QSPI_STEP_DATA (3)
#define QSPI_STEP_WIP  (4)

struct qspi_saved_state {
    uint32_t cr;
    uint32_t lqspi_cr;
    uint32_t lpbk;
    uint32_t ier;
};

/* Bounded by the probed size: a wrapped address could erase the bootloader. */
static uint32_t qspi_flash_bytes;

static bool qspi_flash_in_range(uint32_t offset, uint32_t len) {
    return (qspi_flash_bytes != 0U) && (offset <= qspi_flash_bytes) &&
           (len <= (qspi_flash_bytes - offset));
}

QSPI_INLINE uint32_t qspi_irq_save(void) {
    uint32_t cpsr;

    asm volatile("mrs %0, cpsr\n\tcpsid i" : "=r"(cpsr) : : "memory");
    return cpsr;
}

QSPI_INLINE void qspi_irq_restore(uint32_t cpsr) {
    if ((cpsr & 0x80U) == 0U) {
        asm volatile("cpsie i" ::: "memory");
    }
}

QSPI_INLINE void qspi_io_drain_rx(void) {
    uint32_t i;

    for (i = 0U; i < 128U; i++) {
        if ((qspi->sr & QSPI_IXR_RXNEMPTY_Msk) == 0U) {
            break;
        }
        (void)qspi->rxd;
    }
}

QSPI_INLINE void qspi_io_enter(struct qspi_saved_state* st) {
    uint32_t io_cr;

    dsb();
    isb();

    st->cr = qspi->cr;
    st->lqspi_cr = qspi->lqspi_cr;
    st->lpbk = qspi->lpbk_dly_adj;
    st->ier = qspi->imr;

    qspi->lqspi_cr = st->lqspi_cr & ~QSPI_LQSPI_CR_LINEAR_Msk;
    qspi_io_drain_rx();

    qspi->er = 0U;
    qspi->idr = QSPI_IXR_DISABLE_ALL;
    qspi->sr = QSPI_IXR_DISABLE_ALL;
    qspi->lqspi_cr = 0U;

    io_cr = st->cr;
    io_cr &= ~(QSPI_CR_PRESC_Msk | QSPI_CR_CPOL_Msk | QSPI_CR_CPHA_Msk |
               QSPI_CR_MANSTRTEN_Msk | QSPI_CR_MANSTRT_Msk |
               QSPI_CR_ENDIAN_Msk);
    io_cr |= QSPI_CR_IFMODE_Msk | QSPI_CR_HOLD_B_Msk | QSPI_CR_SSFORCE_Msk |
             QSPI_CR_SSCTRL_Msk | QSPI_CR_FWIDTH_Msk |
             (QSPI_IO_PRESC_DIV8 << QSPI_CR_PRESC_Pos) | QSPI_CR_MSTREN_Msk;
    qspi->cr = io_cr;
    qspi->lpbk_dly_adj = 0U;
    qspi->txwr = 1U;
    qspi->rxwr = 1U;

    qspi_io_drain_rx();
    qspi->sr = QSPI_IXR_DISABLE_ALL;
    qspi->er = QSPI_ER_ENABLE_Msk;
    dsb();
}

QSPI_INLINE void qspi_io_exit(const struct qspi_saved_state* st) {
    qspi->cr |= QSPI_CR_SSCTRL_Msk;
    qspi_io_drain_rx();

    qspi->er = 0U;
    qspi->cr = st->cr;
    qspi->lpbk_dly_adj = st->lpbk;
    qspi->lqspi_cr = st->lqspi_cr;
    qspi->sr = QSPI_IXR_DISABLE_ALL;
    qspi->ier = st->ier;
    qspi->er = QSPI_ER_ENABLE_Msk;

    dsb();
    isb();
}

QSPI_INLINE void qspi_io_cs_low(void) {
    qspi->cr &= ~QSPI_CR_SSCTRL_Msk;
    dsb();
}

QSPI_INLINE void qspi_io_cs_high(void) {
    qspi->cr |= QSPI_CR_SSCTRL_Msk;
    dsb();
}

QSPI_INLINE int qspi_io_wait_rx(uint32_t* out) {
    uint32_t i;

    for (i = 0U; i < QSPI_FIFO_POLL; i++) {
        if ((qspi->sr & QSPI_IXR_RXNEMPTY_Msk) != 0U) {
            *out = qspi->rxd;
            return 0;
        }
    }
    return -1;
}

QSPI_INLINE int qspi_io_wait_tx_empty(void) {
    uint32_t i;

    for (i = 0U; i < QSPI_FIFO_POLL; i++) {
        if ((qspi->sr & QSPI_IXR_TXOW_Msk) != 0U) {
            return 0;
        }
    }
    return -1;
}

QSPI_INLINE int qspi_io_xfer(const uint8_t* tx, uint8_t* rx, uint32_t len) {
    uint32_t off = 0U;

    while ((len - off) >= 4U) {
        uint32_t words = (len - off) >> 2U;
        uint32_t i;

        if (words > QSPI_BURST_WORDS) {
            words = QSPI_BURST_WORDS;
        }

        for (i = 0U; i < words; i++) {
            uint32_t w;

            if (tx != NULL) {
                uint32_t idx = off + (i << 2U);

                w = (uint32_t)tx[idx] | ((uint32_t)tx[idx + 1U] << 8U) |
                    ((uint32_t)tx[idx + 2U] << 16U) |
                    ((uint32_t)tx[idx + 3U] << 24U);
            } else {
                w = QSPI_DUMMY_TX_DATA;
            }
            qspi->txd_00 = w;
        }

        for (i = 0U; i < words; i++) {
            uint32_t w = 0U;

            if (qspi_io_wait_rx(&w) != 0) {
                return -1;
            }
            if (rx != NULL) {
                uint32_t idx = off + (i << 2U);

                rx[idx] = (uint8_t)(w & 0xFFU);
                rx[idx + 1U] = (uint8_t)((w >> 8U) & 0xFFU);
                rx[idx + 2U] = (uint8_t)((w >> 16U) & 0xFFU);
                rx[idx + 3U] = (uint8_t)((w >> 24U) & 0xFFU);
            }
        }

        if (qspi_io_wait_tx_empty() != 0) {
            return -1;
        }
        off += words << 2U;
    }

    if (off < len) {
        uint32_t rem = len - off;
        uint32_t w = 0U;
        uint32_t k;

        if (tx != NULL) {
            for (k = 0U; k < rem; k++) {
                w |= (uint32_t)tx[off + k] << (k << 3U);
            }
        } else {
            w = QSPI_DUMMY_TX_DATA;
        }

        if (rem == 1U) {
            qspi->txd_01 = w;
        } else if (rem == 2U) {
            qspi->txd_10 = w;
        } else {
            qspi->txd_11 = w;
        }

        if (qspi_io_wait_rx(&w) != 0) {
            return -1;
        }
        if (qspi_io_wait_tx_empty() != 0) {
            return -1;
        }

        if (rx != NULL) {
            uint32_t shift = (4U - rem) << 3U;

            for (k = 0U; k < rem; k++) {
                rx[off + k] = (uint8_t)((w >> (shift + (k << 3U))) & 0xFFU);
            }
        }
    }

    return 0;
}

QSPI_INLINE int qspi_io_wren(void) {
    uint8_t cmd = QSPI_CMD_WREN;
    int rc;

    qspi_io_cs_low();
    rc = qspi_io_xfer(&cmd, NULL, 1U);
    qspi_io_cs_high();
    return rc;
}

QSPI_INLINE int qspi_io_wait_wip(void) {
    uint32_t i;

    for (i = 0U; i < QSPI_WIP_POLL; i++) {
        uint8_t tx[2];
        uint8_t rx[2];

        tx[0] = QSPI_CMD_RDSR;
        tx[1] = 0xFFU;
        rx[0] = 0U;
        rx[1] = 0U;

        qspi_io_cs_low();
        if (qspi_io_xfer(tx, rx, 2U) != 0) {
            qspi_io_cs_high();
            return -1;
        }
        qspi_io_cs_high();

        if ((rx[1] & QSPI_SR_WIP) == 0U) {
            return 0;
        }
        delay_loops(QSPI_WIP_LOOPS);
    }

    return -1;
}

static QSPI_RUN_IN_OCM int qspi_ocm_read_id(uint8_t id[3]) {
    struct qspi_saved_state st;
    uint8_t tx[4];
    uint8_t rx[4];
    uint32_t cpsr;
    int rc;

    tx[0] = QSPI_CMD_RDID;
    tx[1] = 0xFFU;
    tx[2] = 0xFFU;
    tx[3] = 0xFFU;

    cpsr = qspi_irq_save();
    qspi_io_enter(&st);

    qspi_io_cs_low();
    rc = qspi_io_xfer(tx, rx, 4U);
    qspi_io_cs_high();

    qspi_io_exit(&st);
    qspi_irq_restore(cpsr);

    if (rc == 0) {
        id[0] = rx[1];
        id[1] = rx[2];
        id[2] = rx[3];
    }
    return rc;
}

static QSPI_RUN_IN_OCM int qspi_ocm_erase(uint8_t cmd, uint32_t offset) {
    struct qspi_saved_state st;
    uint8_t hdr[4];
    uint32_t cpsr;
    int rc;

    hdr[0] = cmd;
    hdr[1] = (uint8_t)((offset >> 16U) & 0xFFU);
    hdr[2] = (uint8_t)((offset >> 8U) & 0xFFU);
    hdr[3] = (uint8_t)(offset & 0xFFU);

    cpsr = qspi_irq_save();
    qspi_io_enter(&st);

    rc = qspi_io_wren();
    if (rc == 0) {
        qspi_io_cs_low();
        rc = qspi_io_xfer(hdr, NULL, 4U);
        qspi_io_cs_high();
        if (rc != 0) {
            rc = -QSPI_STEP_CMD;
        }
    } else {
        rc = -QSPI_STEP_WREN;
    }
    if (rc == 0) {
        rc = qspi_io_wait_wip();
        if (rc != 0) {
            rc = -QSPI_STEP_WIP;
        }
    }

    qspi_io_exit(&st);
    qspi_irq_restore(cpsr);
    return rc;
}

static QSPI_RUN_IN_OCM int qspi_ocm_program_page(uint32_t offset,
                                                 const uint8_t* data,
                                                 uint32_t len) {
    struct qspi_saved_state st;
    uint8_t hdr[4];
    uint32_t cpsr;
    int rc;

    hdr[0] = QSPI_CMD_PP;
    hdr[1] = (uint8_t)((offset >> 16U) & 0xFFU);
    hdr[2] = (uint8_t)((offset >> 8U) & 0xFFU);
    hdr[3] = (uint8_t)(offset & 0xFFU);

    cpsr = qspi_irq_save();
    qspi_io_enter(&st);

    rc = qspi_io_wren();
    if (rc == 0) {
        qspi_io_cs_low();
        rc = qspi_io_xfer(hdr, NULL, 4U);
        if (rc == 0) {
            rc = qspi_io_xfer(data, NULL, len);
            if (rc != 0) {
                rc = -QSPI_STEP_DATA;
            }
        } else {
            rc = -QSPI_STEP_CMD;
        }
        qspi_io_cs_high();
    } else {
        rc = -QSPI_STEP_WREN;
    }
    if (rc == 0) {
        rc = qspi_io_wait_wip();
        if (rc != 0) {
            rc = -QSPI_STEP_WIP;
        }
    }

    qspi_io_exit(&st);
    qspi_irq_restore(cpsr);
    return rc;
}

static void qspi_invalidate_xip(uint32_t offset, uint32_t len) {
    cache_invalidate((const void*)(uintptr_t)(LQSPI_BASE + offset), len);
    asm volatile("mcr p15, 0, %0, c7, c5, 0" : : "r"(0U) : "memory");
    asm volatile("mcr p15, 0, %0, c7, c5, 6" : : "r"(0U) : "memory");
    dsb();
    isb();
}

int qspi_flash_probe(struct qspi_flash_info* info) {
    uint8_t id[3];
    uint32_t size;

    if (info == NULL) {
        return -1;
    }
    if (qspi_ocm_read_id(id) != 0) {
        return -1;
    }
    if ((id[0] == 0x00U) || (id[0] == 0xFFU) || (id[2] < 0x10U) ||
        (id[2] > 0x20U)) {
        return -1;
    }

    size = (id[2] >= 24U) ? QSPI_FLASH_MAX_LINEAR : (1U << id[2]);
    qspi_flash_bytes = size;

    info->jedec_id[0] = id[0];
    info->jedec_id[1] = id[1];
    info->jedec_id[2] = id[2];
    info->size = size;
    return 0;
}

int qspi_flash_erase_sector(uint32_t offset) {
    if (((offset & (QSPI_FLASH_SECTOR_SIZE - 1U)) != 0U) ||
        !qspi_flash_in_range(offset, QSPI_FLASH_SECTOR_SIZE)) {
        return -1;
    }
    if (qspi_ocm_erase(QSPI_CMD_SE_4K, offset) != 0) {
        return -1;
    }
    qspi_invalidate_xip(offset, QSPI_FLASH_SECTOR_SIZE);
    return 0;
}

int qspi_flash_erase_block(uint32_t offset) {
    if (((offset & (QSPI_FLASH_BLOCK_SIZE - 1U)) != 0U) ||
        !qspi_flash_in_range(offset, QSPI_FLASH_BLOCK_SIZE)) {
        return -1;
    }
    if (qspi_ocm_erase(QSPI_CMD_BE_64K, offset) != 0) {
        return -1;
    }
    qspi_invalidate_xip(offset, QSPI_FLASH_BLOCK_SIZE);
    return 0;
}

int qspi_flash_program(uint32_t offset, const uint8_t* data, uint32_t len) {
    uint32_t done = 0U;

    if ((data == NULL) || !qspi_flash_in_range(offset, len)) {
        return -1;
    }

    /* Split at page boundaries; no staging copy keeps the IRQ stack small. */
    while (done < len) {
        uint32_t cur = offset + done;
        uint32_t page_rem =
            QSPI_FLASH_PAGE_SIZE - (cur & (QSPI_FLASH_PAGE_SIZE - 1U));
        uint32_t chunk = ((len - done) < page_rem) ? (len - done) : page_rem;
        int rc;

        rc = qspi_ocm_program_page(cur, &data[done], chunk);
        if (rc != 0) {
            return rc;
        }
        done += chunk;
    }

    qspi_invalidate_xip(offset, len);
    return 0;
}
