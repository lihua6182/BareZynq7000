#ifndef ZYNQ_REGS_MPCORE_H
#define ZYNQ_REGS_MPCORE_H

#include <assert.h>
#include <stddef.h>
#include <stdint.h>

#define MPCORE_BASE  (0xF8F00000U)
struct mpcore {
    volatile uint32_t scu_control;
    volatile const uint32_t scu_config;
    volatile uint32_t scu_cpu_power_status;
    volatile uint32_t scu_invalidate;
    uint32_t reserved0[12];
    volatile uint32_t scu_filtering_start;
    volatile uint32_t scu_filtering_end;
    uint32_t reserved1[2];
    volatile uint32_t scu_access_control;
    volatile uint32_t scu_nonsecure_access;
    uint32_t reserved2[106];
    volatile uint32_t gt_counter_lo;
    volatile uint32_t gt_counter_hi;
    volatile uint32_t gt_control;
    volatile const uint32_t gt_isr;
    volatile uint32_t gt_comparator_lo;
    volatile uint32_t gt_comparator_hi;
    volatile uint32_t gt_auto_increment;
    uint32_t reserved3[249];
    volatile uint32_t ptim_load;
    volatile const uint32_t ptim_counter;
    volatile uint32_t ptim_control;
    volatile uint32_t ptim_isr;
    uint32_t reserved4[4];
    volatile uint32_t wd_load;
    volatile const uint32_t wd_counter;
    volatile uint32_t wd_control;
    volatile uint32_t wd_isr;
};

#define mpcore  ((struct mpcore*)MPCORE_BASE)

#endif
