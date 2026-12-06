#ifndef ZYNQ_REGS_QSPI_H
#define ZYNQ_REGS_QSPI_H

#include <assert.h>
#include <stddef.h>
#include <stdint.h>

#define QSPI_BASE    (0xE000D000U)
struct qspi {
    volatile uint32_t cr;
    volatile uint32_t sr;
    volatile uint32_t ier;
    volatile uint32_t idr;
    volatile const uint32_t imr;
    volatile uint32_t er;
    volatile uint32_t dr;
    volatile uint32_t txd_00;
    volatile const uint32_t rxd;
    volatile uint32_t sicr;
    volatile uint32_t txwr;
    volatile uint32_t rxwr;
    volatile uint32_t gpio;
    uint32_t reserved0;
    volatile uint32_t lpbk_dly_adj;
    uint32_t reserved1[17];
    volatile uint32_t txd_01;
    volatile uint32_t txd_10;
    volatile uint32_t txd_11;
    uint32_t reserved2[5];
    volatile uint32_t lqspi_cr;
    volatile uint32_t lqspi_sr;
    uint32_t reserved3[21];
    volatile uint32_t mod_id;
};

#define qspi    ((struct qspi*)QSPI_BASE)
#define QSPI_CR_MSTREN_Pos    (0U)
#define QSPI_CR_MSTREN_Msk    (0x1U)
#define QSPI_CR_CPOL_Pos      (1U)
#define QSPI_CR_CPOL_Msk      (0x2U)
#define QSPI_CR_CPHA_Pos      (2U)
#define QSPI_CR_CPHA_Msk      (0x4U)
#define QSPI_CR_PRESC_MAXIMUM (0x7U)
#define QSPI_CR_PRESC_Pos     (3U)
#define QSPI_CR_PRESC_Msk     (0x38U)
#define QSPI_CR_FWIDTH_Pos    (6U)
#define QSPI_CR_FWIDTH_Msk    (0xC0U)
#define QSPI_CR_REF_CLK_Pos   (8U)
#define QSPI_CR_REF_CLK_Msk   (0x100U)
#define QSPI_CR_SSCTRL_Pos    (10U)
#define QSPI_CR_SSCTRL_Msk    (0x400U)
#define QSPI_CR_SSFORCE_Pos   (14U)
#define QSPI_CR_SSFORCE_Msk   (0x4000U)
#define QSPI_CR_MANSTRTEN_Pos (15U)
#define QSPI_CR_MANSTRTEN_Msk (0x8000U)
#define QSPI_CR_MANSTRT_Pos   (16U)
#define QSPI_CR_MANSTRT_Msk   (0x10000U)
#define QSPI_CR_HOLD_B_Pos    (19U)
#define QSPI_CR_HOLD_B_Msk    (0x80000U)
#define QSPI_CR_ENDIAN_Pos    (26U)
#define QSPI_CR_ENDIAN_Msk    (0x4000000U)
#define QSPI_CR_IFMODE_Pos    (31U)
#define QSPI_CR_IFMODE_Msk    (0x80000000U)
#define QSPI_IXR_RXOVR_Pos    (0U)
#define QSPI_IXR_RXOVR_Msk    (0x1U)
#define QSPI_IXR_TXOW_Pos     (2U)
#define QSPI_IXR_TXOW_Msk     (0x4U)
#define QSPI_IXR_TXFULL_Pos   (3U)
#define QSPI_IXR_TXFULL_Msk   (0x8U)
#define QSPI_IXR_RXNEMPTY_Pos (4U)
#define QSPI_IXR_RXNEMPTY_Msk (0x10U)
#define QSPI_IXR_RXFULL_Pos   (5U)
#define QSPI_IXR_RXFULL_Msk   (0x20U)
#define QSPI_IXR_TXUF_Pos     (6U)
#define QSPI_IXR_TXUF_Msk     (0x40U)
#define QSPI_IXR_DISABLE_ALL  (0x7DU)
#define QSPI_ISR_RESET_STATE (0x4U)
#define QSPI_ER_ENABLE_Pos (0U)
#define QSPI_ER_ENABLE_Msk (0x1U)
#define QSPI_DR_INIT_Pos  (0U)
#define QSPI_DR_INIT_Msk  (0xFFU)
#define QSPI_DR_AFTER_Pos (8U)
#define QSPI_DR_AFTER_Msk (0xFF00U)
#define QSPI_SICR_MASK_Pos (0U)
#define QSPI_SICR_MASK_Msk (0xFFU)
#define QSPI_TXWR_MASK_Pos (0U)
#define QSPI_TXWR_MASK_Msk (0x3FU)
#define QSPI_RXWR_MASK_Pos (0U)
#define QSPI_RXWR_MASK_Msk (0x3FU)
#define QSPI_FIFO_DEPTH (0x3FU)
#define QSPI_LQSPI_CR_INST_Pos    (0U)
#define QSPI_LQSPI_CR_INST_Msk    (0xFFU)
#define QSPI_LQSPI_CR_MODE_ON_Pos (24U)
#define QSPI_LQSPI_CR_MODE_ON_Msk (0x1000000U)
#define QSPI_LQSPI_CR_MODE_EN_Pos (25U)
#define QSPI_LQSPI_CR_MODE_EN_Msk (0x2000000U)
#define QSPI_LQSPI_CR_U_PAGE_Pos  (28U)
#define QSPI_LQSPI_CR_U_PAGE_Msk  (0x10000000U)
#define QSPI_LQSPI_CR_SEP_BUS_Pos (29U)
#define QSPI_LQSPI_CR_SEP_BUS_Msk (0x20000000U)
#define QSPI_LQSPI_CR_TWO_MEM_Pos (30U)
#define QSPI_LQSPI_CR_TWO_MEM_Msk (0x40000000U)
#define QSPI_LQSPI_CR_LINEAR_Pos  (31U)
#define QSPI_LQSPI_CR_LINEAR_Msk  (0x80000000U)
#define QSPI_LQSPI_CR_RST_STATE   (0x8000016BU)
#define QSPI_LPBK_DLY_ADJ_USE_LPBK_Pos (5U)
#define QSPI_LPBK_DLY_ADJ_USE_LPBK_Msk (0x20U)
#define QSPI_DUMMY_TX_DATA (0xFFFFFFFFU)

#endif
