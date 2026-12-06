#ifndef ZYNQ_REGS_SPI_H
#define ZYNQ_REGS_SPI_H

#include <assert.h>
#include <stddef.h>
#include <stdint.h>

#define SPI0_BASE    (0xE0006000U)
#define SPI1_BASE    (0xE0007000U)
struct spi {
    volatile uint32_t cr;
    volatile uint32_t sr;
    volatile uint32_t ier;
    volatile uint32_t idr;
    volatile const uint32_t imr;
    volatile uint32_t er;
    volatile uint32_t dr;
    volatile uint32_t txd;
    volatile const uint32_t rxd;
    volatile uint32_t sicr;
    volatile uint32_t txwr;
    volatile uint32_t rxwr;
    uint32_t reserved0[51];
    volatile const uint32_t mod_id_reg0;
};

#define spi0    ((struct spi*)SPI0_BASE)
#define spi1    ((struct spi*)SPI1_BASE)
#define SPI_CR_MSTREN_Pos     (0U)
#define SPI_CR_MSTREN_Msk     (0x1U)
#define SPI_CR_CPOL_Pos       (1U)
#define SPI_CR_CPOL_Msk       (0x2U)
#define SPI_CR_CPHA_Pos       (2U)
#define SPI_CR_CPHA_Msk       (0x4U)
#define SPI_CR_PRESC_MAXIMUM  (0x7U)
#define SPI_CR_SSCTRL_MAXIMUM (0xFU)
#define SPI_CR_PRESC_Pos      (3U)
#define SPI_CR_PRESC_Msk      (0x38U)
#define SPI_CR_SSDECEN_Pos    (9U)
#define SPI_CR_SSDECEN_Msk    (0x200U)
#define SPI_CR_SSCTRL_Pos     (10U)
#define SPI_CR_SSCTRL_Msk     (0x3C00U)
#define SPI_CR_SSFORCE_Pos    (14U)
#define SPI_CR_SSFORCE_Msk    (0x4000U)
#define SPI_CR_MANSTRT_Pos    (16U)
#define SPI_CR_MANSTRT_Msk    (0x10000U)
#define SPI_CR_RESET_STATE    (0x20000U)
#define SPI_IXR_RXOVR_Pos    (0U)
#define SPI_IXR_RXOVR_Msk    (0x1U)
#define SPI_IXR_MODF_Pos     (1U)
#define SPI_IXR_MODF_Msk     (0x2U)
#define SPI_IXR_TXOW_Pos     (2U)
#define SPI_IXR_TXOW_Msk     (0x4U)
#define SPI_IXR_TXFULL_Pos   (3U)
#define SPI_IXR_TXFULL_Msk   (0x8U)
#define SPI_IXR_RXNEMPTY_Pos (4U)
#define SPI_IXR_RXNEMPTY_Msk (0x10U)
#define SPI_IXR_RXFULL_Pos   (5U)
#define SPI_IXR_RXFULL_Msk   (0x20U)
#define SPI_IXR_TXUF_Pos     (6U)
#define SPI_IXR_TXUF_Msk     (0x40U)
#define SPI_IXR_MASK_Msk     (0x7FU)
#define SPI_ER_ENABLE_Pos (0U)
#define SPI_ER_ENABLE_Msk (0x1U)
#define SPI_DR_INIT_Pos  (0U)
#define SPI_DR_INIT_Msk  (0xFFU)
#define SPI_DR_AFTER_Pos (8U)
#define SPI_DR_AFTER_Msk (0xFF00U)
#define SPI_DR_BTWN_Pos  (16U)
#define SPI_DR_BTWN_Msk  (0xFF0000U)
#define SPI_SICR_MASK_Pos (0U)
#define SPI_SICR_MASK_Msk (0xFFU)
#define SPI_TXWR_MASK_Pos (0U)
#define SPI_TXWR_MASK_Msk (0x7FU)
#define SPI_RXWR_MASK_Pos (0U)
#define SPI_RXWR_MASK_Msk (0x7FU)
#define SPI_FIFO_DEPTH (0x80U)

#endif
