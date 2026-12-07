#include "dfu_boot.h"

#include "zynq_cache.h"
#include "zynq_soc.h"
#include "zynq_qspi.h"

/* SLCR.REBOOT_STATUS[31:24] persists across PSS_RST_CTRL soft resets. */
#define DFU_TRIGGER_MAGIC (0xDFU)
#define DFU_TRIGGER_SHIFT (24U)
#define DFU_TRIGGER_MASK  (0xFF000000U)

#define ARM_BRANCH_OPCODE_MASK (0xFF000000U)
#define ARM_BRANCH_OPCODE      (0xEA000000U)

bool dfu_trigger_check_and_clear(void) {
    uint32_t val = (slcr->reboot_status >> DFU_TRIGGER_SHIFT) & 0xFFU;

    if (val != DFU_TRIGGER_MAGIC) {
        return false;
    }

    slcr->unlock = SLCR_UNLOCK_KEY;
    slcr->reboot_status &= ~DFU_TRIGGER_MASK;
    slcr->lock = SLCR_LOCK_KEY;
    dsb();
    return true;
}

void dfu_system_reset(void) {
    asm volatile("cpsid if" ::: "memory");
    slcr->unlock = SLCR_UNLOCK_KEY;
    slcr->pss_rst_ctrl = 1U;
    dsb();
    for (;;) {
    }
}

void dfu_reboot_to_dfu(void) {
    slcr->unlock = SLCR_UNLOCK_KEY;
    slcr->reboot_status = (slcr->reboot_status & ~DFU_TRIGGER_MASK) |
                          (DFU_TRIGGER_MAGIC << DFU_TRIGGER_SHIFT);
    slcr->lock = SLCR_LOCK_KEY;
    dsb();
    dfu_system_reset();
}

bool dfu_app_is_valid(void) {
    const struct dfu_app_header* header = (const void*)(uintptr_t)DFU_APP_ADDR;
    const uint8_t* payload = (const void*)(header + 1);
    struct qspi_flash_info flash;
    if (qspi_flash_probe(&flash) != 0 ||
        flash.size <= DFU_APP_OFFSET + DFU_HEADER_SIZE) {
        return false;
    }
    cache_invalidate(header, sizeof(*header));
    uint32_t size = header->payload_size;
    if (header->magic != DFU_APP_MAGIC || size < 32U ||
        size > flash.size - DFU_APP_OFFSET - DFU_HEADER_SIZE) {
        return false;
    }
    cache_invalidate(payload, size);
    if ((*(const uint32_t*)payload & ARM_BRANCH_OPCODE_MASK) != ARM_BRANCH_OPCODE) {
        return false;
    }
    uint32_t crc = UINT32_MAX;
    for (uint32_t i = 0; i < size; i++) {
        crc ^= payload[i];
        for (unsigned bit = 0; bit < 8; bit++) {
            crc = (crc >> 1) ^ ((0U - (crc & 1U)) & 0xEDB88320U);
        }
    }
    return ~crc == header->payload_crc32;
}

void dfu_jump_to_app(void) {
    void (*entry)(void) =
        (void (*)(void))(uintptr_t)(DFU_APP_ADDR + DFU_HEADER_SIZE);

    asm volatile("cpsid if" ::: "memory");

    ttc0->counter_control_1 = 1U;
    ttc0->interrupt_enable_1 = 0U;
    (void)ttc0->interrupt_register_1;

    gicd->ctlr = 0U;
    gicc->ctlr = 0U;
    gicd->icenabler[0] = 0xFFFFFFFFU;
    gicd->icenabler[1] = 0xFFFFFFFFU;
    gicd->icenabler[2] = 0xFFFFFFFFU;
    dsb();

    cache_clean_inv_all();
    cache_invalidate_icache_all();

    entry();

    for (;;) {
    }
}
