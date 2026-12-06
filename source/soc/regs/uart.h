#ifndef ZYNQ_REGS_UART_H
#define ZYNQ_REGS_UART_H

#include <assert.h>
#include <stddef.h>
#include <stdint.h>

#define UART0_BASE   (0xE0000000U)
#define UART1_BASE   (0xE0001000U)
struct uart {
    volatile uint32_t cr;
    volatile uint32_t mr;
    volatile uint32_t ier;
    volatile uint32_t idr;
    volatile const uint32_t imr;
    volatile uint32_t isr;
    volatile uint32_t baudgen;
    volatile uint32_t rxtout;
    volatile uint32_t rxwm;
    volatile uint32_t modemcr;
    volatile uint32_t modemsr;
    volatile const uint32_t sr;
    volatile uint32_t fifo;
    volatile uint32_t bauddiv;
    volatile uint32_t flowdel;
    uint32_t reserved0[2];
    volatile uint32_t txwm;
};

#define uart0   ((struct uart*)UART0_BASE)
#define uart1   ((struct uart*)UART1_BASE)
#define UART_CR_RXRST      (0x1U)
#define UART_CR_TXRST      (0x2U)
#define UART_CR_RX_EN      (0x4U)
#define UART_CR_RX_DIS     (0x8U)
#define UART_CR_TX_EN      (0x10U)
#define UART_CR_TX_DIS     (0x20U)
#define UART_CR_EN_DIS_Pos (2U)
#define UART_CR_EN_DIS_Msk (0x3CU)
#define UART_CR_TORST      (0x40U)
#define UART_CR_STARTBRK   (0x80U)
#define UART_CR_STOPBRK    (0x100U)
#define UART_MR_CHARLEN_8_BIT    (0x0U)
#define UART_MR_CHMODE_NORM      (0x0U)
#define UART_MR_PARITY_EVEN      (0x0U)
#define UART_MR_STOPMODE_1_BIT   (0x0U)
#define UART_MR_CLKSEL           (0x1U)
#define UART_MR_CHARLEN_7_BIT    (0x4U)
#define UART_MR_CHARLEN_6_BIT    (0x6U)
#define UART_MR_CHARLEN_Pos      (1U)
#define UART_MR_CHARLEN_Msk      (0x6U)
#define UART_MR_PARITY_ODD       (0x8U)
#define UART_MR_PARITY_SPACE     (0x10U)
#define UART_MR_PARITY_MARK      (0x18U)
#define UART_MR_PARITY_NONE      (0x20U)
#define UART_MR_PARITY_Pos       (3U)
#define UART_MR_PARITY_Msk       (0x38U)
#define UART_MR_STOPMODE_1_5_BIT (0x40U)
#define UART_MR_STOPMODE_2_BIT   (0x80U)
#define UART_MR_STOPMODE_Msk     (0xC0U)
#define UART_MR_CHMODE_ECHO      (0x100U)
#define UART_MR_CHMODE_L_LOOP    (0x200U)
#define UART_MR_CHMODE_Pos       (8U)
#define UART_MR_CHMODE_Msk       (0x300U)
#define UART_MR_CHMODE_R_LOOP    (0x300U)
#define UART_MR_CCLK             (0x400U)
#define UART_IXR_RXOVR    (0x1U)
#define UART_IXR_RXEMPTY  (0x2U)
#define UART_IXR_RXFULL   (0x4U)
#define UART_IXR_TXEMPTY  (0x8U)
#define UART_IXR_TXFULL   (0x10U)
#define UART_IXR_OVER     (0x20U)
#define UART_IXR_FRAMING  (0x40U)
#define UART_IXR_PARITY   (0x80U)
#define UART_IXR_TOUT     (0x100U)
#define UART_IXR_DMS      (0x200U)
#define UART_IXR_TTRIG    (0x400U)
#define UART_IXR_TNFUL    (0x800U)
#define UART_IXR_TOVR     (0x1000U)
#define UART_IXR_RBRK     (0x2000U)
#define UART_IXR_MASK_Pos (0U)
#define UART_IXR_MASK_Msk (0x3FFFU)
#define UART_BAUDGEN_DISABLE   (0x0U)
#define UART_BAUDGEN_RESET_VAL (0x28BU)
#define UART_BAUDGEN_MASK_Pos  (0U)
#define UART_BAUDGEN_MASK_Msk  (0xFFFFU)
#define UART_BAUDDIV_RESET_VAL (0xFU)
#define UART_BAUDDIV_MASK_Pos  (0U)
#define UART_BAUDDIV_MASK_Msk  (0xFFU)
#define UART_RXTOUT_DISABLE  (0x0U)
#define UART_RXTOUT_MASK_Pos (0U)
#define UART_RXTOUT_MASK_Msk (0xFFU)
#define UART_RXWM_DISABLE   (0x0U)
#define UART_RXWM_RESET_VAL (0x20U)
#define UART_RXWM_MASK_Pos  (0U)
#define UART_RXWM_MASK_Msk  (0x3FU)
#define UART_TXWM_RESET_VAL (0x20U)
#define UART_TXWM_MASK_Pos  (0U)
#define UART_TXWM_MASK_Msk  (0x3FU)
#define UART_MODEMCR_DTR (0x1U)
#define UART_MODEMCR_RTS (0x2U)
#define UART_MODEMCR_FCM (0x20U)
#define UART_MODEMSR_DCTS (0x1U)
#define UART_MODEMSR_DDSR (0x2U)
#define UART_MODEMSR_TERI (0x4U)
#define UART_MODEMSR_DDCD (0x8U)
#define UART_MODEMSR_CTS  (0x10U)
#define UART_MODEMSR_DSR  (0x20U)
#define UART_MODEMSR_RI   (0x40U)
#define UART_MODEMSR_DCD  (0x80U)
#define UART_MODEMSR_FCMS (0x100U)
#define UART_SR_RXOVR   (0x1U)
#define UART_SR_RXEMPTY (0x2U)
#define UART_SR_RXFULL  (0x4U)
#define UART_SR_TXEMPTY (0x8U)
#define UART_SR_TXFULL  (0x10U)
#define UART_SR_RACTIVE (0x400U)
#define UART_SR_TACTIVE (0x800U)
#define UART_SR_FLOWDEL (0x1000U)
#define UART_SR_TTRIG   (0x2000U)
#define UART_SR_TNFUL   (0x4000U)
#define UART_RXBS_BYTE0_PARE (0x1U)
#define UART_RXBS_BYTE0_FRME (0x2U)
#define UART_RXBS_BYTE0_BRKE (0x4U)
#define UART_RXBS_MASK_Pos   (0U)
#define UART_RXBS_MASK_Msk   (0x7U)
#define UART_RXBS_BYTE1_PARE (0x8U)
#define UART_RXBS_BYTE1_FRME (0x10U)
#define UART_RXBS_BYTE1_BRKE (0x20U)
#define UART_RXBS_BYTE2_PARE (0x40U)
#define UART_RXBS_BYTE2_FRME (0x80U)
#define UART_RXBS_BYTE2_BRKE (0x100U)
#define UART_RXBS_BYTE3_PARE (0x200U)
#define UART_RXBS_BYTE3_FRME (0x400U)
#define UART_RXBS_BYTE3_BRKE (0x800U)

#endif
