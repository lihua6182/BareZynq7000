#ifndef ZYNQ_REGS_DEVCFG_H
#define ZYNQ_REGS_DEVCFG_H

#include <assert.h>
#include <stddef.h>
#include <stdint.h>

#define DEVCFG_BASE  (0xF8007000U)
struct devcfg {
    volatile uint32_t ctrl;
    volatile uint32_t lock;
    volatile uint32_t cfg;
    volatile uint32_t int_sts;
    volatile uint32_t int_mask;
    volatile uint32_t status;
    volatile uint32_t dma_src_addr;
    volatile uint32_t dma_dest_addr;
    volatile uint32_t dma_src_len;
    volatile uint32_t dma_dest_len;
    volatile uint32_t rom_shadow;
    volatile uint32_t multiboot_addr;
    volatile uint32_t sw_id;
    volatile uint32_t unlock;
    uint32_t reserved0[18];
    volatile uint32_t mctrl;
    uint32_t reserved1[31];
    volatile uint32_t xadcif_cfg;
    volatile uint32_t xadcif_int_sts;
    volatile uint32_t xadcif_int_mask;
    volatile const uint32_t xadcif_msts;
    volatile uint32_t xadcif_cmdfifo;
    volatile const uint32_t xadcif_rdfifo;
    volatile uint32_t xadcif_mctl;
};

#define devcfg  ((struct devcfg*)DEVCFG_BASE)
#define DEVCFG_CTRL_DAP_EN_Pos          (0U)
#define DEVCFG_CTRL_DAP_EN_Msk          (0x7U)
#define DEVCFG_CTRL_SEU_EN_Pos          (8U)
#define DEVCFG_CTRL_SEU_EN_Msk          (0x100U)
#define DEVCFG_CTRL_PCFG_AES_EN_Pos     (9U)
#define DEVCFG_CTRL_PCFG_AES_EN_Msk     (0xE00U)
#define DEVCFG_CTRL_PCFG_AES_FUSE_Pos   (12U)
#define DEVCFG_CTRL_PCFG_AES_FUSE_Msk   (0x1000U)
#define DEVCFG_CTRL_USER_MODE_Pos       (15U)
#define DEVCFG_CTRL_USER_MODE_Msk       (0x8000U)
#define DEVCFG_CTRL_JTAG_CHAIN_DIS_Pos  (23U)
#define DEVCFG_CTRL_JTAG_CHAIN_DIS_Msk  (0x800000U)
#define DEVCFG_CTRL_MULTIBOOT_EN_Pos    (24U)
#define DEVCFG_CTRL_MULTIBOOT_EN_Msk    (0x1000000U)
#define DEVCFG_CTRL_PCAP_RATE_EN_Pos    (25U)
#define DEVCFG_CTRL_PCAP_RATE_EN_Msk    (0x2000000U)
#define DEVCFG_CTRL_PCAP_MODE_Pos       (26U)
#define DEVCFG_CTRL_PCAP_MODE_Msk       (0x4000000U)
#define DEVCFG_CTRL_PCAP_PR_Pos         (27U)
#define DEVCFG_CTRL_PCAP_PR_Msk         (0x8000000U)
#define DEVCFG_CTRL_PCFG_POR_CNT_4K_Pos (29U)
#define DEVCFG_CTRL_PCFG_POR_CNT_4K_Msk (0x20000000U)
#define DEVCFG_CTRL_PCFG_PROG_B_Pos     (30U)
#define DEVCFG_CTRL_PCFG_PROG_B_Msk     (0x40000000U)
#define DEVCFG_CTRL_FORCE_RST_Pos       (31U)
#define DEVCFG_CTRL_FORCE_RST_Msk       (0x80000000U)
#define DEVCFG_LOCK_SEU_Pos       (2U)
#define DEVCFG_LOCK_SEU_Msk       (0x4U)
#define DEVCFG_LOCK_AES_EN_Pos    (3U)
#define DEVCFG_LOCK_AES_EN_Msk    (0x8U)
#define DEVCFG_LOCK_AES_EFUSE_Pos (4U)
#define DEVCFG_LOCK_AES_EFUSE_Msk (0x10U)
#define DEVCFG_IXR_PCFG_DONE_Pos     (2U)
#define DEVCFG_IXR_PCFG_DONE_Msk     (0x4U)
#define DEVCFG_IXR_PCFG_CFG_RST_Pos  (3U)
#define DEVCFG_IXR_PCFG_CFG_RST_Msk  (0x8U)
#define DEVCFG_IXR_PCFG_POR_B_Pos    (4U)
#define DEVCFG_IXR_PCFG_POR_B_Msk    (0x10U)
#define DEVCFG_IXR_PCFG_SEU_ERR_Pos  (5U)
#define DEVCFG_IXR_PCFG_SEU_ERR_Msk  (0x20U)
#define DEVCFG_IXR_PCFG_HMAC_ERR_Pos (6U)
#define DEVCFG_IXR_PCFG_HMAC_ERR_Msk (0x40U)
#define DEVCFG_IXR_DMA_DONE_Pos      (13U)
#define DEVCFG_IXR_DMA_DONE_Msk      (0x2000U)
#define DEVCFG_IXR_P2D_LEN_ERR_Pos   (11U)
#define DEVCFG_IXR_P2D_LEN_ERR_Msk   (0x800U)
#define DEVCFG_IXR_DMA_Q_OV_Pos      (14U)
#define DEVCFG_IXR_DMA_Q_OV_Msk      (0x4000U)
#define DEVCFG_IXR_DMA_CMD_ERR_Pos   (15U)
#define DEVCFG_IXR_DMA_CMD_ERR_Msk   (0x8000U)
#define DEVCFG_IXR_RD_FIFO_LVL_Pos   (16U)
#define DEVCFG_IXR_RD_FIFO_LVL_Msk   (0x10000U)
#define DEVCFG_IXR_WR_FIFO_LVL_Pos   (17U)
#define DEVCFG_IXR_WR_FIFO_LVL_Msk   (0x20000U)
#define DEVCFG_IXR_RX_FIFO_OV_Pos    (18U)
#define DEVCFG_IXR_RX_FIFO_OV_Msk    (0x40000U)
#define DEVCFG_IXR_AXI_RERR_Pos      (20U)
#define DEVCFG_IXR_AXI_RERR_Msk      (0x100000U)
#define DEVCFG_IXR_AXI_RTO_Pos       (21U)
#define DEVCFG_IXR_AXI_RTO_Msk       (0x200000U)
#define DEVCFG_IXR_AXI_WERR_Pos      (22U)
#define DEVCFG_IXR_AXI_WERR_Msk      (0x400000U)
#define DEVCFG_IXR_AXI_WTO_Pos       (23U)
#define DEVCFG_IXR_AXI_WTO_Msk       (0x800000U)
#define DEVCFG_IXR_ALL_Msk           (0xF7F8EFU)
#define DEVCFG_IXR_PSS_GPWRDWN_B_Pos (29U)
#define DEVCFG_IXR_PSS_GPWRDWN_B_Msk (0x20000000U)
#define DEVCFG_STATUS_EFUSE_BBRAM_KEY_DISABLE_Pos (3U)
#define DEVCFG_STATUS_EFUSE_BBRAM_KEY_DISABLE_Msk (0x8U)
#define DEVCFG_STATUS_PCFG_INIT_Pos               (4U)
#define DEVCFG_STATUS_PCFG_INIT_Msk               (0x10U)
#define DEVCFG_STATUS_PSS_GPWRDWN_B               (0x200U)
#define DEVCFG_STATUS_DMA_DONE_CNT_Pos            (28U)
#define DEVCFG_STATUS_DMA_DONE_CNT_Msk            (0x30000000U)
#define DEVCFG_STATUS_TX_FIFO_LVL_Pos             (12U)
#define DEVCFG_STATUS_TX_FIFO_LVL_Msk             (0x7F000U)
#define DEVCFG_STATUS_RX_FIFO_LVL_Pos             (20U)
#define DEVCFG_STATUS_RX_FIFO_LVL_Msk             (0x1F00000U)
#define DEVCFG_STATUS_DMA_CMD_Q_E_Pos             (30U)
#define DEVCFG_STATUS_DMA_CMD_Q_E_Msk             (0x40000000U)
#define DEVCFG_STATUS_DMA_CMD_Q_F_Pos             (31U)
#define DEVCFG_STATUS_DMA_CMD_Q_F_Msk             (0x80000000U)
#define DEVCFG_DMA_LEN_Pos         (0U)
#define DEVCFG_DMA_LEN_Msk         (0x7FFFFFFU)
#define DEVCFG_DMA_INVALID_ADDRESS (0xFFFFFFFFU)
#define DEVCFG_MCTRL_PCFG_POR_B_Pos      (8U)
#define DEVCFG_MCTRL_PCFG_POR_B_Msk      (0x100U)
#define DEVCFG_MCTRL_PCAP_LPBK_Pos       (4U)
#define DEVCFG_MCTRL_PCAP_LPBK_Msk       (0x10U)
#define DEVCFG_MCTRL_PCAP_PS_VERSION_Pos (28U)
#define DEVCFG_MCTRL_PCAP_PS_VERSION_Msk (0xF0000000U)
#define DEVCFG_CFG_FIFO_QUARTER  (0x0U)
#define DEVCFG_CFG_FIFO_HALF     (0x1U)
#define DEVCFG_CFG_FIFO_3QUARTER (0x2U)
#define DEVCFG_CFG_FIFO_EMPTY    (0x4U)
#define DEVCFG_UNLOCK_DATA (0x757BDF0DU)
#define DEVCFG_CONFIG_RESET_VALUE (0x508U)

#endif
