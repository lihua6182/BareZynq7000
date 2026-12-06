#ifndef ZYNQ_REGS_OCM_H
#define ZYNQ_REGS_OCM_H

#include <assert.h>
#include <stddef.h>
#include <stdint.h>

#define OCM_BASE     (0xF800C000U)
struct ocm {
    volatile uint32_t ocm_parity_ctrl;
    volatile uint32_t ocm_parity_erraddress;
    volatile uint32_t ocm_irq_sts;
    volatile uint32_t ocm_control;
};

#define ocm     ((struct ocm*)OCM_BASE)

#endif
