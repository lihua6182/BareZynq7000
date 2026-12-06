#ifndef ZYNQ_REGS_GIC_H
#define ZYNQ_REGS_GIC_H

#include <assert.h>
#include <stddef.h>
#include <stdint.h>

#define GICD_BASE    (0xF8F01000U)
#define GICC_BASE    (0xF8F00100U)
struct gicd {
    volatile uint32_t ctlr;        /* 0x000 */
    volatile const uint32_t typer; /* 0x004 */
    uint32_t reserved0[30];
    volatile uint32_t igroupr[3]; /* 0x080 */
    uint32_t reserved1[29];
    volatile uint32_t isenabler[3]; /* 0x100 */
    uint32_t reserved2[29];
    volatile uint32_t icenabler[3]; /* 0x180 */
    uint32_t reserved3[157];
    volatile uint32_t ipriorityr[24]; /* 0x400 */
    uint32_t reserved4[232];
    volatile uint32_t itargetsr[24]; /* 0x800 */
};

static_assert(offsetof(struct gicd, igroupr) == 0x080, "gicd layout");
static_assert(offsetof(struct gicd, isenabler) == 0x100, "gicd layout");
static_assert(offsetof(struct gicd, icenabler) == 0x180, "gicd layout");
static_assert(offsetof(struct gicd, ipriorityr) == 0x400, "gicd layout");
static_assert(offsetof(struct gicd, itargetsr) == 0x800, "gicd layout");

struct gicc {
    volatile uint32_t ctlr;      /* 0x000 */
    volatile uint32_t pmr;       /* 0x004 */
    volatile uint32_t bpr;       /* 0x008 */
    volatile const uint32_t iar; /* 0x00C */
    volatile uint32_t eoir;      /* 0x010 */
};

#define gicd    ((struct gicd*)GICD_BASE)
#define gicc    ((struct gicc*)GICC_BASE)

#endif
