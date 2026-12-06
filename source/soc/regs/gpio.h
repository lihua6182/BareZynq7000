#ifndef ZYNQ_REGS_GPIO_H
#define ZYNQ_REGS_GPIO_H

#include <assert.h>
#include <stddef.h>
#include <stdint.h>

#define GPIO_BASE    (0xE000A000U)
struct gpio {
    volatile uint32_t mask_data_0_lsw;
    volatile uint32_t mask_data_0_msw;
    volatile uint32_t mask_data_1_lsw;
    volatile uint32_t mask_data_1_msw;
    volatile uint32_t mask_data_2_lsw;
    volatile uint32_t mask_data_2_msw;
    volatile uint32_t mask_data_3_lsw;
    volatile uint32_t mask_data_3_msw;
    uint32_t reserved0[8];
    volatile uint32_t data_0;
    volatile uint32_t data_1;
    volatile uint32_t data_2;
    volatile uint32_t data_3;
    uint32_t reserved1[4];
    volatile const uint32_t data_0_ro;
    volatile const uint32_t data_1_ro;
    volatile const uint32_t data_2_ro;
    volatile const uint32_t data_3_ro;
    uint32_t reserved2[101];
    volatile uint32_t dirm_0;
    volatile uint32_t oen_0;
    volatile const uint32_t int_mask_0;
    volatile uint32_t int_en_0;
    volatile uint32_t int_dis_0;
    volatile uint32_t int_stat_0;
    volatile uint32_t int_type_0;
    volatile uint32_t int_polarity_0;
    volatile uint32_t int_any_0;
    uint32_t reserved3[7];
    volatile uint32_t dirm_1;
    volatile uint32_t oen_1;
    volatile const uint32_t int_mask_1;
    volatile uint32_t int_en_1;
    volatile uint32_t int_dis_1;
    volatile uint32_t int_stat_1;
    volatile uint32_t int_type_1;
    volatile uint32_t int_polarity_1;
    volatile uint32_t int_any_1;
    uint32_t reserved4[7];
    volatile uint32_t dirm_2;
    volatile uint32_t oen_2;
    volatile const uint32_t int_mask_2;
    volatile uint32_t int_en_2;
    volatile uint32_t int_dis_2;
    volatile uint32_t int_stat_2;
    volatile uint32_t int_type_2;
    volatile uint32_t int_polarity_2;
    volatile uint32_t int_any_2;
    uint32_t reserved5[7];
    volatile uint32_t dirm_3;
    volatile uint32_t oen_3;
    volatile const uint32_t int_mask_3;
    volatile uint32_t int_en_3;
    volatile uint32_t int_dis_3;
    volatile uint32_t int_stat_3;
    volatile uint32_t int_type_3;
    volatile uint32_t int_polarity_3;
    volatile uint32_t int_any_3;
};

#define gpio    ((struct gpio*)GPIO_BASE)
#define GPIO_INTTYPE_BANK1_RESET (0x3FFFFFU)
#define GPIO_INTTYPE_BANK0_RESET (0xFFFFFFFFU)
#define GPIO_INTTYPE_BANK2_RESET (0xFFFFFFFFU)
#define GPIO_INTTYPE_BANK3_RESET (0xFFFFFFFFU)
#define GPIO_INTTYPE_BANK4_RESET (0xFFFFFFFFU)
#define GPIO_INTTYPE_BANK5_RESET (0xFFFFFFFFU)
#define GPIO_PS_GPIO_BASEADDR (0xFF0B0000U)
#define GPIO_ZERO (0x0U)
#define GPIO_ONE (0x1U)
#define GPIO_TWO (0x2U)
#define GPIO_THREE (0x3U)
#define GPIO_FOUR (0x4U)
#define GPIO_SIX (0x6U)

#endif
