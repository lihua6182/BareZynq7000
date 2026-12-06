#ifndef ZYNQ_REGS_I2C_H
#define ZYNQ_REGS_I2C_H

#include <assert.h>
#include <stddef.h>
#include <stdint.h>

#define I2C0_BASE    (0xE0004000U)
#define I2C1_BASE    (0xE0005000U)
struct i2c {
    volatile uint32_t cr;
    volatile const uint32_t sr;
    volatile uint32_t addr;
    volatile uint32_t data;
    volatile uint32_t isr;
    volatile uint32_t trans_size;
    volatile uint32_t slv_pause;
    volatile uint32_t time_out;
    volatile const uint32_t imr;
    volatile uint32_t ier;
    volatile uint32_t idr;
};

#define i2c0    ((struct i2c*)I2C0_BASE)
#define i2c1    ((struct i2c*)I2C1_BASE)
#define I2C_CR_RD_WR_Pos    (0U)
#define I2C_CR_RD_WR_Msk    (0x1U)
#define I2C_CR_MS_Pos       (1U)
#define I2C_CR_MS_Msk       (0x2U)
#define I2C_CR_NEA_Pos      (2U)
#define I2C_CR_NEA_Msk      (0x4U)
#define I2C_CR_ACKEN_Pos    (3U)
#define I2C_CR_ACKEN_Msk    (0x8U)
#define I2C_CR_HOLD_Pos     (4U)
#define I2C_CR_HOLD_Msk     (0x10U)
#define I2C_CR_SLVMON_Pos   (5U)
#define I2C_CR_SLVMON_Msk   (0x20U)
#define I2C_CR_CLR_FIFO_Pos (6U)
#define I2C_CR_CLR_FIFO_Msk (0x40U)
#define I2C_CR_DIV_B_Pos    (8U)
#define I2C_CR_DIV_B_Msk    (0x3F00U)
#define I2C_CR_DIV_A_Pos    (14U)
#define I2C_CR_DIV_A_Msk    (0xC000U)
#define I2C_DIV_A_MAX (0x4U)
#define I2C_SR_RXRW_Pos  (3U)
#define I2C_SR_RXRW_Msk  (0x8U)
#define I2C_SR_RXDV_Pos  (5U)
#define I2C_SR_RXDV_Msk  (0x20U)
#define I2C_SR_TXDV_Pos  (6U)
#define I2C_SR_TXDV_Msk  (0x40U)
#define I2C_SR_RXOVF_Pos (7U)
#define I2C_SR_RXOVF_Msk (0x80U)
#define I2C_SR_BA_Pos    (8U)
#define I2C_SR_BA_Msk    (0x100U)
#define I2C_ADDR_MASK_Pos (0U)
#define I2C_ADDR_MASK_Msk (0x3FFU)
#define I2C_DATA_INTR_DEPTH (0xEU)
#define I2C_DATA_MASK_Pos   (0U)
#define I2C_DATA_MASK_Msk   (0xFFU)
#define I2C_IXR_COMP_Pos     (0U)
#define I2C_IXR_COMP_Msk     (0x1U)
#define I2C_IXR_DATA_Pos     (1U)
#define I2C_IXR_DATA_Msk     (0x2U)
#define I2C_IXR_NACK_Pos     (2U)
#define I2C_IXR_NACK_Msk     (0x4U)
#define I2C_IXR_TO_Pos       (3U)
#define I2C_IXR_TO_Msk       (0x8U)
#define I2C_IXR_SLV_RDY_Pos  (4U)
#define I2C_IXR_SLV_RDY_Msk  (0x10U)
#define I2C_IXR_RX_OVR_Pos   (5U)
#define I2C_IXR_RX_OVR_Msk   (0x20U)
#define I2C_IXR_TX_OVR_Pos   (6U)
#define I2C_IXR_TX_OVR_Msk   (0x40U)
#define I2C_IXR_RX_UNF_Pos   (7U)
#define I2C_IXR_RX_UNF_Msk   (0x80U)
#define I2C_IXR_ARB_LOST_Pos (9U)
#define I2C_IXR_ARB_LOST_Msk (0x200U)
#define I2C_IXR_ALL_INTR_Msk (0x2FFU)
#define I2C_IXR_DEFAULT_Msk  (0x2FFU)
#define I2C_TRANS_SIZE_Pos (0U)
#define I2C_TRANS_SIZE_Msk (0xFFU)
#define I2C_FIFO_DEPTH (0x10U)
#define I2C_SLV_PAUSE_Pos (0U)
#define I2C_SLV_PAUSE_Msk (0xFU)
#define I2C_TIME_OUT_Pos (0U)
#define I2C_TIME_OUT_Msk (0xFFU)
#define I2C_TO_RESET_VALUE (0xFFU)
#define I2C_POLL_DEFAULT_TIMEOUT_VAL (0x3E8U)

#endif
