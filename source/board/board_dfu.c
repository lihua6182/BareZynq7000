#include "board_dfu.h"

#include "zynq_cache.h"

/* SLCR.REBOOT_STATUS[31:24] persists across PSS_RST_CTRL soft resets. */
#define DFU_TRIGGER_MAGIC (0xDFU)
#define DFU_TRIGGER_SHIFT (24U)
#define DFU_TRIGGER_MASK  (0xFF000000U)

#define ARM_BRANCH_OPCODE_MASK (0xFF000000U)
#define ARM_BRANCH_OPCODE      (0xEA000000U)

static void dfu_l1_dcache_clean_inv_all(void) {
    uint32_t ccsidr;
    uint32_t line_shift;
    uint32_t ways;
    uint32_t sets;
    uint32_t way_shift;
    uint32_t way;
    uint32_t set;

    asm volatile("mcr p15, 2, %0, c0, c0, 0" : : "r"(0U) : "memory");
    isb();
    asm volatile("mrc p15, 1, %0, c0, c0, 0" : "=r"(ccsidr));

    line_shift = (ccsidr & 7U) + 4U;
    ways = ((ccsidr >> 3U) & 0x3FFU) + 1U;
    sets = ((ccsidr >> 13U) & 0x7FFFU) + 1U;
    way_shift =
        (ways > 1U) ? (32U - (uint32_t)__builtin_clz(ways - 1U)) : 0U;

    for (way = 0U; way < ways; way++) {
        for (set = 0U; set < sets; set++) {
            uint32_t val = (way << way_shift) | (set << line_shift);

            asm volatile("mcr p15, 0, %0, c7, c14, 2" : : "r"(val) : "memory");
        }
    }
    dsb();
}

static void dfu_l2_cache_clean_inv_all(void) {
    uint32_t ways;
    uint32_t mask;

    if ((l2c->control & 1U) == 0U) {
        return;
    }

    ways = ((l2c->aux_cnt & (1U << 16U)) != 0U) ? 16U : 8U;
    mask = (1U << ways) - 1U;

    l2c->clean_inv_way = mask;
    while ((l2c->clean_inv_way & mask) != 0U) {
    }
    l2c->cache_sync = 0U;
    dsb();
}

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
    uint32_t magic;
    uint32_t vec0;

    cache_invalidate((const void*)(uintptr_t)DFU_APP_ADDR,
                     DFU_HEADER_SIZE + 32U);
    magic = *(volatile const uint32_t*)(uintptr_t)DFU_APP_ADDR;
    vec0 = *(volatile const uint32_t*)(uintptr_t)(DFU_APP_ADDR +
                                                  DFU_HEADER_SIZE);

    return (magic == DFU_APP_MAGIC) &&
           ((vec0 & ARM_BRANCH_OPCODE_MASK) == ARM_BRANCH_OPCODE);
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

    dfu_l1_dcache_clean_inv_all();
    dfu_l2_cache_clean_inv_all();
    asm volatile("mcr p15, 0, %0, c7, c5, 0" : : "r"(0U) : "memory");
    asm volatile("mcr p15, 0, %0, c7, c5, 6" : : "r"(0U) : "memory");
    dsb();
    isb();

    entry();

    for (;;) {
    }
}
