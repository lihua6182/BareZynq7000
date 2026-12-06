#ifndef ZYNQ_REGS_TTC_H
#define ZYNQ_REGS_TTC_H

#include <assert.h>
#include <stddef.h>
#include <stdint.h>

#define TTC0_BASE    (0xF8001000U)
#define TTC1_BASE    (0xF8002000U)
struct ttc {
    volatile uint32_t clock_control_1;
    volatile uint32_t clock_control_2;
    volatile uint32_t clock_control_3;
    volatile uint32_t counter_control_1;
    volatile uint32_t counter_control_2;
    volatile uint32_t counter_control_3;
    volatile const uint32_t counter_value_1;
    volatile const uint32_t counter_value_2;
    volatile const uint32_t counter_value_3;
    volatile uint32_t interval_counter_1;
    volatile uint32_t interval_counter_2;
    volatile uint32_t interval_counter_3;
    volatile uint32_t match_1_counter_1;
    volatile uint32_t match_1_counter_2;
    volatile uint32_t match_1_counter_3;
    volatile uint32_t match_2_counter_1;
    volatile uint32_t match_2_counter_2;
    volatile uint32_t match_2_counter_3;
    volatile uint32_t match_3_counter_1;
    volatile uint32_t match_3_counter_2;
    volatile uint32_t match_3_counter_3;
    volatile uint32_t interrupt_register_1;
    volatile uint32_t interrupt_register_2;
    volatile uint32_t interrupt_register_3;
    volatile uint32_t interrupt_enable_1;
    volatile uint32_t interrupt_enable_2;
    volatile uint32_t interrupt_enable_3;
    volatile uint32_t event_control_timer_1;
    volatile uint32_t event_control_timer_2;
    volatile uint32_t event_control_timer_3;
    volatile const uint32_t event_register_1;
    volatile const uint32_t event_register_2;
    volatile const uint32_t event_register_3;
};

#define ttc0    ((struct ttc*)TTC0_BASE)
#define ttc1    ((struct ttc*)TTC1_BASE)
#define TTC_CLK_CNTRL_PS_EN_Pos    (0U)
#define TTC_CLK_CNTRL_PS_EN_Msk    (0x1U)
#define TTC_CLK_CNTRL_PS_DISABLE   (0x10U)
#define TTC_CLK_CNTRL_PS_VAL_Pos   (1U)
#define TTC_CLK_CNTRL_PS_VAL_Msk   (0x1EU)
#define TTC_CLK_CNTRL_SRC_Pos      (5U)
#define TTC_CLK_CNTRL_SRC_Msk      (0x20U)
#define TTC_CLK_CNTRL_EXT_EDGE_Pos (6U)
#define TTC_CLK_CNTRL_EXT_EDGE_Msk (0x40U)
#define TTC_CNT_CNTRL_DIS_Pos      (0U)
#define TTC_CNT_CNTRL_DIS_Msk      (0x1U)
#define TTC_CNT_CNTRL_INT_Pos      (1U)
#define TTC_CNT_CNTRL_INT_Msk      (0x2U)
#define TTC_CNT_CNTRL_DECR_Pos     (2U)
#define TTC_CNT_CNTRL_DECR_Msk     (0x4U)
#define TTC_CNT_CNTRL_MATCH_Pos    (3U)
#define TTC_CNT_CNTRL_MATCH_Msk    (0x8U)
#define TTC_CNT_CNTRL_RST_Pos      (4U)
#define TTC_CNT_CNTRL_RST_Msk      (0x10U)
#define TTC_CNT_CNTRL_EN_WAVE_Pos  (5U)
#define TTC_CNT_CNTRL_EN_WAVE_Msk  (0x20U)
#define TTC_CNT_CNTRL_RESET_VALUE  (0x21U)
#define TTC_CNT_CNTRL_POL_WAVE_Pos (6U)
#define TTC_CNT_CNTRL_POL_WAVE_Msk (0x40U)
#define TTC_COUNT_VALUE_Pos (0U)
#define TTC_COUNT_VALUE_Msk (0xFFFFFFFFU)
#define TTC_INTERVAL_VAL_Pos (0U)
#define TTC_INTERVAL_VAL_Msk (0xFFFFFFFFU)
#define TTC_MATCH_MASK_Pos (0U)
#define TTC_MATCH_MASK_Msk (0xFFFFFFFFU)
#define TTC_NUM_MATCH_REG (0x3U)
#define TTC_IXR_INTERVAL_Pos (0U)
#define TTC_IXR_INTERVAL_Msk (0x1U)
#define TTC_IXR_MATCH_0_Pos  (1U)
#define TTC_IXR_MATCH_0_Msk  (0x2U)
#define TTC_IXR_MATCH_1_Pos  (2U)
#define TTC_IXR_MATCH_1_Msk  (0x4U)
#define TTC_IXR_MATCH_2_Pos  (3U)
#define TTC_IXR_MATCH_2_Msk  (0x8U)
#define TTC_IXR_CNT_OVR_Pos  (4U)
#define TTC_IXR_CNT_OVR_Msk  (0x10U)
#define TTC_IXR_ALL_Pos      (0U)
#define TTC_IXR_ALL_Msk      (0x1FU)

#endif
