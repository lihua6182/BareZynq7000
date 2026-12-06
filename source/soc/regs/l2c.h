#ifndef ZYNQ_REGS_L2C_H
#define ZYNQ_REGS_L2C_H

#include <assert.h>
#include <stddef.h>
#include <stdint.h>

#define L2C_BASE     (0xF8F02000U)
struct l2c {
    uint32_t reserved0[64];
    volatile uint32_t control;        /* 0x100 */
    volatile uint32_t aux_cnt;        /* 0x104 */
    volatile uint32_t tag_ram_cntrl;  /* 0x108 */
    volatile uint32_t data_ram_cntrl; /* 0x10C */
    uint32_t reserved1[392];
    volatile uint32_t cache_sync; /* 0x730 */
    uint32_t reserved2[15];
    volatile uint32_t inv_line_pa; /* 0x770 */
    uint32_t reserved3[2];
    volatile uint32_t inv_way; /* 0x77C */
    uint32_t reserved4[12];
    volatile uint32_t clean_line_pa; /* 0x7B0 */
    uint32_t reserved5[18];
    volatile uint32_t clean_inv_way; /* 0x7FC */
};

static_assert(offsetof(struct l2c, control) == 0x100, "l2c layout");
static_assert(offsetof(struct l2c, cache_sync) == 0x730, "l2c layout");
static_assert(offsetof(struct l2c, inv_line_pa) == 0x770, "l2c layout");
static_assert(offsetof(struct l2c, inv_way) == 0x77C, "l2c layout");
static_assert(offsetof(struct l2c, clean_line_pa) == 0x7B0, "l2c layout");
static_assert(offsetof(struct l2c, clean_inv_way) == 0x7FC, "l2c layout");
#define l2c     ((struct l2c*)L2C_BASE)

#endif
