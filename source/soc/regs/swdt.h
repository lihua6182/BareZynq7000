#ifndef ZYNQ_REGS_SWDT_H
#define ZYNQ_REGS_SWDT_H

#include <assert.h>
#include <stddef.h>
#include <stdint.h>

#define SWDT_BASE    (0xF8005000U)
struct swdt {
    volatile uint32_t mode;
    volatile uint32_t control;
    volatile uint32_t restart;
    volatile const uint32_t status;
};

#define swdt    ((struct swdt*)SWDT_BASE)

#endif
