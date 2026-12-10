#include "zynq_qspi.h"

#include <stddef.h>
#include <string.h>

#include "regs/base.h"
#include "regs/qspi.h"
#include "regs/slcr.h"
#include "zynq_cache.h"
#include "zynq_common.h"

#define QSPI_CMD_WREN   (0x06U)
#define QSPI_CMD_RDSR   (0x05U)
#define QSPI_CMD_RDID   (0x9FU)
#define QSPI_CMD_PP     (0x02U)
#define QSPI_CMD_SE_4K  (0x20U)
#define QSPI_CMD_BE_64K (0xD8U)

#define QSPI_SR_WEL (0x02U)
#define QSPI_SR_WIP (0x01U)

#define QSPI_IO_PRESC_DIV8 (2U)
#define QSPI_REF_DIV_Pos   (8U)
#define QSPI_REF_DIV_Msk   (0x3FU << QSPI_REF_DIV_Pos)
#define QSPI_IO_REF_DIV    (5U)
#define QSPI_BURST_WORDS   (32U)
#define QSPI_FIFO_POLL     (1000000U)
#define QSPI_WIP_LOOPS     (2000U)

#define QSPI_RUN_IN_OCM __attribute__((section(".fast"), noinline))
#define QSPI_INLINE     static inline __attribute__((always_inline))

#define QSPI_STEP_WREN (1)
#define QSPI_STEP_CMD  (2)
#define QSPI_STEP_DATA (3)
#define QSPI_STEP_WIP  (4)

struct qspi_saved_state {
    uint32_t clk_ctrl;
    uint32_t cr;
    uint32_t lqspi_cr;
    uint32_t lpbk;
    uint32_t ier;
    uint32_t txwr;
    uint32_t rxwr;
};

static uint32_t qspi_flash_bytes;

static bool qspi_flash_in_range(uint32_t offset, uint32_t len) {
    return (qspi_flash_bytes != 0U) && (offset <= qspi_flash_bytes) &&
           (len <= (qspi_flash_bytes - offset));
}

QSPI_INLINE uint32_t qspi_irq_save(void) {
    uint32_t cpsr;

    asm volatile("mrs %0, cpsr\n\tcpsid if" : "=r"(cpsr) : : "memory");
    return cpsr;
}

QSPI_INLINE void qspi_irq_restore(uint32_t cpsr) {
    if ((cpsr & 0x40U) == 0U) {
        asm volatile("cpsie f" ::: "memory");
    }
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

/* Called only from OCM, with IRQ/FIQ masked and the controller disabled.
 * UG585 clock dividers support glitch-free dynamic divisor changes; keep the
 * PLL source and clock gate unchanged. No controller reset is needed here.
 */
QSPI_INLINE void qspi_ref_clock_set(uint32_t clk_ctrl) {
    if (slcr->lqspi_clk_ctrl != clk_ctrl) {
        slcr->unlock = SLCR_UNLOCK_KEY;
        slcr->lqspi_clk_ctrl = clk_ctrl;
        (void)slcr->lqspi_clk_ctrl;
        dsb();
        slcr->lock = SLCR_LOCK_KEY;
        dsb();
    }
}

QSPI_INLINE void qspi_io_enter(struct qspi_saved_state* st) {
    uint32_t io_cr;
    uint32_t io_clk_ctrl;

    dsb();
    isb();

    st->clk_ctrl = slcr->lqspi_clk_ctrl;
    st->cr = qspi->cr;
    st->lqspi_cr = qspi->lqspi_cr;
    st->lpbk = qspi->lpbk_dly_adj;
    st->ier = qspi->imr;
    st->txwr = qspi->txwr;
    st->rxwr = qspi->rxwr;

    qspi->lqspi_cr = st->lqspi_cr & ~QSPI_LQSPI_CR_LINEAR_Msk;
    qspi_io_drain_rx();

    qspi->er = 0U;
    qspi->idr = QSPI_IXR_DISABLE_ALL;
    qspi->sr = QSPI_IXR_DISABLE_ALL;
    qspi->lqspi_cr = 0U;
    dsb();

    /* soc_init selects IO_PLL (~1 GHz). IO mode requires QSPI_REF_CLK >
     * CPU_1x (up to ~167 MHz). The 50 MHz XIP setup uses IO_PLL / 10
     * with /2 baud and loopback; temporarily use /5 here, then /8 baud
     * without loopback for ~25 MHz IO. Preserve faster reference clocks.
     */
    io_clk_ctrl = st->clk_ctrl;
    if (((io_clk_ctrl & QSPI_REF_DIV_Msk) >> QSPI_REF_DIV_Pos) >
        QSPI_IO_REF_DIV) {
        io_clk_ctrl = (io_clk_ctrl & ~QSPI_REF_DIV_Msk) |
                      (QSPI_IO_REF_DIV << QSPI_REF_DIV_Pos);
    }
    qspi_ref_clock_set(io_clk_ctrl);

    io_cr = st->cr;
    io_cr &=
        ~(QSPI_CR_PRESC_Msk | QSPI_CR_CPOL_Msk | QSPI_CR_CPHA_Msk |
          QSPI_CR_MANSTRTEN_Msk | QSPI_CR_MANSTRT_Msk | QSPI_CR_ENDIAN_Msk);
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
    dsb();
    qspi_ref_clock_set(st->clk_ctrl);
    qspi->cr = st->cr;
    qspi->lpbk_dly_adj = st->lpbk;
    qspi->lqspi_cr = st->lqspi_cr;
    qspi->sr = QSPI_IXR_DISABLE_ALL;
    qspi->txwr = st->txwr;
    qspi->rxwr = st->rxwr;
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

static QSPI_RUN_IN_OCM void qspi_io_resync(void) {
    uint32_t cr = qspi->cr | QSPI_CR_SSCTRL_Msk;
    qspi->er = 0U;
    slcr->unlock = SLCR_UNLOCK_KEY;
    slcr->lqspi_rst_ctrl = 3U;
    dsb();
    slcr->lqspi_rst_ctrl = 0U;
    delay_loops(100U);
    slcr->lock = SLCR_LOCK_KEY;
    qspi->lqspi_cr = 0U;
    qspi->cr = cr;
    qspi->lpbk_dly_adj = 0U;
    qspi->txwr = 1U;
    qspi->rxwr = 1U;
    qspi->er = QSPI_ER_ENABLE_Msk;
    dsb();
}

static QSPI_RUN_IN_OCM int qspi_read_status(uint8_t* status) {
    uint8_t tx[2] = {QSPI_CMD_RDSR, 0xFFU};
    uint8_t rx[2];
    qspi_io_cs_low();
    int rc = qspi_io_xfer(tx, rx, sizeof(tx));
    qspi_io_cs_high();
    if (rc == 0) {
        *status = rx[1];
    } else {
        qspi_io_resync();
    }
    return rc;
}

static QSPI_RUN_IN_OCM int qspi_io_wren(void) {
    uint8_t cmd = QSPI_CMD_WREN;
    uint8_t status;
    qspi_io_cs_low();
    int rc = qspi_io_xfer(&cmd, NULL, 1U);
    qspi_io_cs_high();
    if (rc != 0) {
        qspi_io_resync();
        return -QSPI_STEP_WREN;
    }
    if (qspi_read_status(&status) != 0 ||
        (status & (QSPI_SR_WIP | QSPI_SR_WEL)) != QSPI_SR_WEL) {
        return -QSPI_STEP_WREN;
    }
    return 0;
}

static QSPI_RUN_IN_OCM int qspi_wait_readable(int rc) {
    if (rc != 0) {
        qspi_io_resync();
    }
    for (;;) {
        uint8_t status;
        if (qspi_read_status(&status) == 0) {
            if ((status & QSPI_SR_WIP) == 0U) {
                return rc;
            }
        } else {
            rc = -QSPI_STEP_WIP;
        }
        delay_loops(QSPI_WIP_LOOPS);
    }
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
    if (rc != 0) {
        qspi_io_resync();
    }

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
        rc = qspi_wait_readable(rc);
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
        rc = qspi_wait_readable(rc);
    }

    qspi_io_exit(&st);
    qspi_irq_restore(cpsr);
    return rc;
}

static void qspi_invalidate_xip(uint32_t offset, uint32_t len) {
    cache_invalidate((const void*)(uintptr_t)(LQSPI_BASE + offset), len);
    cache_invalidate_icache_all();
}

int qspi_flash_probe(struct qspi_flash_info* info) {
    uint8_t id[3];
    uint32_t size;

    qspi_flash_bytes = 0U;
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

static int qspi_erase(uint32_t offset, uint32_t size, uint8_t cmd) {
    if (((offset & (size - 1U)) != 0U) || !qspi_flash_in_range(offset, size)) {
        return -1;
    }
    int rc = qspi_ocm_erase(cmd, offset);
    qspi_invalidate_xip(offset, size);
    if (rc != 0) {
        return rc;
    }
    const volatile uint32_t* words =
        (const volatile uint32_t*)(uintptr_t)(LQSPI_BASE + offset);
    for (uint32_t i = 0; i < size / sizeof(*words); i++) {
        if (words[i] != UINT32_MAX) {
            return -1;
        }
    }
    return 0;
}

int qspi_flash_erase_sector(uint32_t offset) {
    return qspi_erase(offset, QSPI_FLASH_SECTOR_SIZE, QSPI_CMD_SE_4K);
}

int qspi_flash_erase_block(uint32_t offset) {
    return qspi_erase(offset, QSPI_FLASH_BLOCK_SIZE, QSPI_CMD_BE_64K);
}

int qspi_flash_program(uint32_t offset, const uint8_t* data, uint32_t len) {
    uint32_t done = 0U;

    if ((data == NULL) || !qspi_flash_in_range(offset, len)) {
        return -1;
    }

    uint8_t page[QSPI_FLASH_PAGE_SIZE];
    while (done < len) {
        uint32_t cur = offset + done;
        uint32_t page_rem =
            QSPI_FLASH_PAGE_SIZE - (cur & (QSPI_FLASH_PAGE_SIZE - 1U));
        uint32_t chunk = ((len - done) < page_rem) ? (len - done) : page_rem;
        int rc;

        memcpy(page, &data[done], chunk);
        rc = qspi_ocm_program_page(cur, page, chunk);
        qspi_invalidate_xip(cur, chunk);
        if (rc != 0) {
            return rc;
        }
        if (memcmp(page, (const void*)(uintptr_t)(LQSPI_BASE + cur), chunk) !=
            0) {
            return -QSPI_STEP_DATA;
        }
        done += chunk;
    }

    return 0;
}
