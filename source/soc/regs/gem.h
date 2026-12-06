#ifndef ZYNQ_REGS_GEM_H
#define ZYNQ_REGS_GEM_H

#include <assert.h>
#include <stddef.h>
#include <stdint.h>

#define GEM0_BASE    (0xE000B000U)
#define GEM1_BASE    (0xE000C000U)
struct gem {
    volatile uint32_t nwctrl;
    volatile uint32_t nwcfg;
    volatile const uint32_t nwsr;
    uint32_t reserved0;
    volatile uint32_t dmacr;
    volatile uint32_t txsr;
    volatile uint32_t rxqbase;
    volatile uint32_t txqbase;
    volatile uint32_t rxsr;
    volatile uint32_t isr;
    volatile uint32_t ier;
    volatile uint32_t idr;
    volatile uint32_t imr;
    volatile uint32_t phymntnc;
    volatile const uint32_t rxpause;
    volatile uint32_t txpause;
    uint32_t reserved1[16];
    volatile uint32_t hashl;
    volatile uint32_t hashh;
    volatile uint32_t laddr1l;
    volatile uint32_t laddr1h;
    volatile uint32_t laddr2l;
    volatile uint32_t laddr2h;
    volatile uint32_t laddr3l;
    volatile uint32_t laddr3h;
    volatile uint32_t laddr4l;
    volatile uint32_t laddr4h;
    volatile uint32_t match1;
    volatile uint32_t match2;
    volatile uint32_t match3;
    volatile uint32_t match4;
    volatile uint32_t wake_on_lan;
    volatile uint32_t stretch;
    volatile uint32_t stacked_vlan;
    volatile uint32_t tx_pfc_pause;
    volatile uint32_t spec_addr1_mask_bot;
    volatile uint32_t spec_addr1_mask_top;
    uint32_t reserved2[11];
    volatile const uint32_t module_id;
    volatile const uint32_t octets_tx_bot;
    volatile const uint32_t octets_tx_top;
    volatile const uint32_t frames_tx;
    volatile const uint32_t broadcast_frames_tx;
    volatile uint32_t multi_frames_tx;
    volatile const uint32_t pause_frames_tx;
    volatile const uint32_t frames_64b_tx;
    volatile const uint32_t frames_65to127b_tx;
    volatile const uint32_t frames_128to255b_tx;
    volatile const uint32_t frames_256to511b_tx;
    volatile const uint32_t frames_512to1023b_tx;
    volatile const uint32_t frames_1024to1518b_tx;
    uint32_t reserved3;
    volatile const uint32_t tx_under_runs;
    volatile const uint32_t single_collisn_frames;
    volatile const uint32_t multi_collisn_frames;
    volatile const uint32_t excessive_collisns;
    volatile const uint32_t late_collisns;
    volatile const uint32_t deferred_tx_frames;
    volatile const uint32_t carrier_sense_errs;
    volatile const uint32_t octets_rx_bot;
    volatile const uint32_t octets_rx_top;
    volatile uint32_t frames_rx;
    volatile const uint32_t bdcast_fames_rx;
    volatile const uint32_t multi_frames_rx;
    volatile const uint32_t pause_rx;
    volatile const uint32_t frames_64b_rx;
    volatile const uint32_t frames_65to127b_rx;
    volatile const uint32_t frames_128to255b_rx;
    volatile const uint32_t frames_256to511b_rx;
    volatile const uint32_t frames_512to1023b_rx;
    volatile const uint32_t frames_1024to1518b_rx;
    uint32_t reserved4;
    volatile const uint32_t undersz_rx;
    volatile const uint32_t oversz_rx;
    volatile const uint32_t jab_rx;
    volatile const uint32_t fcs_errors;
    volatile const uint32_t length_field_errors;
    volatile const uint32_t rxsymbcnt;
    volatile const uint32_t rxaligncnt;
    volatile const uint32_t rx_resource_errors;
    volatile const uint32_t rxorcnt;
    volatile uint32_t ip_hdr_csum_errors;
    volatile const uint32_t tcp_csum_errors;
    volatile const uint32_t udp_csum_errors;
    uint32_t reserved5[5];
    volatile uint32_t timer_strobe_s;
    volatile uint32_t timer_strobe_ns;
    volatile uint32_t ptp_sec;
    volatile uint32_t ptp_nanosec;
    volatile uint32_t timer_adjust;
    volatile uint32_t timer_incr;
    volatile const uint32_t ptp_tx_s;
    volatile const uint32_t ptp_tx_ns;
    volatile const uint32_t ptp_rx_s;
    volatile const uint32_t ptp_rx_ns;
    volatile const uint32_t ptp_peer_tx_s;
    volatile const uint32_t ptp_peer_tx_ns;
    volatile const uint32_t ptp_peer_rx_s;
    volatile const uint32_t ptp_peer_rx_ns;
    uint32_t reserved6[33];
    volatile const uint32_t design_cfg2;
    volatile const uint32_t design_cfg3;
    volatile const uint32_t design_cfg4;
    volatile const uint32_t design_cfg5;
};

#define gem0    ((struct gem*)GEM0_BASE)
#define gem1    ((struct gem*)GEM1_BASE)
#define GEM_MAX_TYPE_ID   (0x4U)
#define GEM_MAX_HASH_BITS (0x40U)
#define GEM_MAX_RXBD      (0x80U)
#define GEM_MAX_TXBD      (0x80U)
#define GEM_SEND (0x1U)
#define GEM_RECV (0x2U)
#define GEM_RX_SCR_BYPASS_SIZE (0x1U)
#define GEM_RX_SYNC_RESET_SIZE (0x1U)
#define GEM_RX_BUF_SIZE_JUMBO  (0x2800U)
#define GEM_SCREEN_TYPE2_REG0 (0x540U)
#define GEM_ENABLE_HS_MAC_SIZE (0x1U)
#define GEM_NWCTRL_LOOPEN_Pos  (1U)
#define GEM_NWCTRL_LOOPEN_Msk  (0x2U)
#define GEM_NWCTRL_RXEN_Pos    (2U)
#define GEM_NWCTRL_RXEN_Msk    (0x4U)
#define GEM_NWCTRL_TXEN_Pos    (3U)
#define GEM_NWCTRL_TXEN_Msk    (0x8U)
#define GEM_NWCTRL_MDEN_Pos    (4U)
#define GEM_NWCTRL_MDEN_Msk    (0x10U)
#define GEM_NWCTRL_STARTTX_Pos (9U)
#define GEM_NWCTRL_STARTTX_Msk (0x200U)
#define GEM_NWCTRL_PAUSETX_Pos (11U)
#define GEM_NWCTRL_PAUSETX_Msk (0x800U)
#define GEM_NWCFG_100_Pos         (0U)
#define GEM_NWCFG_100_Msk         (0x1U)
#define GEM_NWCFG_FDEN_Pos        (1U)
#define GEM_NWCFG_FDEN_Msk        (0x2U)
#define GEM_NWCFG_JUMBO_Pos       (3U)
#define GEM_NWCFG_JUMBO_Msk       (0x8U)
#define GEM_NWCFG_COPYALLEN_Pos   (4U)
#define GEM_NWCFG_COPYALLEN_Msk   (0x10U)
#define GEM_NWCFG_MDC_SHIFT_Msk   (0x12U)
#define GEM_NWCFG_XTADDMACHEN_Pos (9U)
#define GEM_NWCFG_XTADDMACHEN_Msk (0x200U)
#define GEM_NWCFG_1000_Pos        (10U)
#define GEM_NWCFG_1000_Msk        (0x400U)
#define GEM_NWCFG_PCSSEL_Pos      (11U)
#define GEM_NWCFG_PCSSEL_Msk      (0x800U)
#define GEM_NWCFG_RETRYTESTEN_Pos (12U)
#define GEM_NWCFG_RETRYTESTEN_Msk (0x1000U)
#define GEM_NWCFG_PAUSEEN_Pos     (13U)
#define GEM_NWCFG_PAUSEEN_Msk     (0x2000U)
#define GEM_NWCFG_RXOFFS_Pos      (14U)
#define GEM_NWCFG_RXOFFS_Msk      (0xC000U)
#define GEM_NWCFG_LENERRDSCRD_Pos (16U)
#define GEM_NWCFG_LENERRDSCRD_Msk (0x10000U)
#define GEM_NWCFG_RESET_Pos       (19U)
#define GEM_NWCFG_RESET_Msk       (0x80000U)
#define GEM_NWCFG_MDCCLKDIV_Pos   (18U)
#define GEM_NWCFG_MDCCLKDIV_Msk   (0x1C0000U)
#define GEM_NWCFG_DWIDTH_64_Pos   (21U)
#define GEM_NWCFG_DWIDTH_64_Msk   (0x200000U)
#define GEM_NWCFG_DWIDTH_128_Pos  (22U)
#define GEM_NWCFG_DWIDTH_128_Msk  (0x400000U)
#define GEM_NWCFG_HDRXEN_Pos      (25U)
#define GEM_NWCFG_HDRXEN_Msk      (0x2000000U)
#define GEM_NWCFG_SGMIIEN_Pos     (27U)
#define GEM_NWCFG_SGMIIEN_Msk     (0x8000000U)
#define GEM_NWCFG_IPDSTRETCH_Pos  (28U)
#define GEM_NWCFG_IPDSTRETCH_Msk  (0x10000000U)
#define GEM_NWSR_MDIO_Pos     (1U)
#define GEM_NWSR_MDIO_Msk     (0x2U)
#define GEM_NWSR_MDIOIDLE_Pos (2U)
#define GEM_NWSR_MDIOIDLE_Msk (0x4U)
#define GEM_DMACR_SINGLE_AHB_BURST (0x1U)
#define GEM_DMACR_INCR4_AHB_BURST  (0x4U)
#define GEM_DMACR_INCR8_AHB_BURST  (0x8U)
#define GEM_DMACR_INCR16_AHB_BURST (0x10U)
#define GEM_DMACR_BLENGTH_Pos      (0U)
#define GEM_DMACR_BLENGTH_Msk      (0x1FU)
#define GEM_DMACR_ENDIAN_Pos       (7U)
#define GEM_DMACR_ENDIAN_Msk       (0x80U)
#define GEM_DMACR_RXSIZE_Pos       (8U)
#define GEM_DMACR_RXSIZE_Msk       (0x300U)
#define GEM_DMACR_TXSIZE_Pos       (10U)
#define GEM_DMACR_TXSIZE_Msk       (0x400U)
#define GEM_DMACR_RXEXTEND_Pos     (28U)
#define GEM_DMACR_RXEXTEND_Msk     (0x10000000U)
#define GEM_DMACR_TXEXTEND_Pos     (29U)
#define GEM_DMACR_TXEXTEND_Msk     (0x20000000U)
#define GEM_DMACR_ADDR_WIDTH_64    (0x40000000U)
#define GEM_TXSR_USEDREAD_Pos (0U)
#define GEM_TXSR_USEDREAD_Msk (0x1U)
#define GEM_TXSR_FRAMERX_Pos  (1U)
#define GEM_TXSR_FRAMERX_Msk  (0x2U)
#define GEM_TXSR_RXOVR_Pos    (2U)
#define GEM_TXSR_RXOVR_Msk    (0x4U)
#define GEM_TXSR_TXGO_Pos     (3U)
#define GEM_TXSR_TXGO_Msk     (0x8U)
#define GEM_TXSR_TXCOMPL_Pos  (5U)
#define GEM_TXSR_TXCOMPL_Msk  (0x20U)
#define GEM_TXSR_URUN_Pos     (6U)
#define GEM_TXSR_URUN_Msk     (0x40U)
#define GEM_TXSR_HRESPNOK_Pos (8U)
#define GEM_TXSR_HRESPNOK_Msk (0x100U)
#define GEM_RXSR_BUFFNA_Pos   (0U)
#define GEM_RXSR_BUFFNA_Msk   (0x1U)
#define GEM_RXSR_FRAMERX_Pos  (1U)
#define GEM_RXSR_FRAMERX_Msk  (0x2U)
#define GEM_RXSR_RXOVR_Pos    (2U)
#define GEM_RXSR_RXOVR_Msk    (0x4U)
#define GEM_RXSR_HRESPNOK_Pos (3U)
#define GEM_RXSR_HRESPNOK_Msk (0x8U)
#define GEM_SR_ALL_Pos (0U)
#define GEM_SR_ALL_Msk (0xFFFFFFFFU)
#define GEM_HS_MAC_SPEED_SIZE (0x3U)
#define GEM_PCS_CON_AUTO_NEG_Pos (12U)
#define GEM_PCS_CON_AUTO_NEG_Msk (0x1000U)
#define GEM_LINK_STATUS_SIZE (0x1U)
#define GEM_USX_SPEED_SIZE (0x3U)
#define GEM_SERDES_RATE_SIZE (0x2U)
#define GEM_TX_EN_SIZE         (0x1U)
#define GEM_TX_SCR_BYPASS_SIZE (0x1U)
#define GEM_SIGNAL_OK_SIZE (0x1U)
#define GEM_BLOCK_LOCK_SIZE (0x1U)
#define GEM_NO_PCS_SIZE (0x1U)
#define GEM_HIGH_SPEED_SIZE (0x1U)
#define GEM_INTQ1SR_RXCOMPL_Pos (1U)
#define GEM_INTQ1SR_RXCOMPL_Msk (0x2U)
#define GEM_INTQ1SR_TXERR_Pos   (6U)
#define GEM_INTQ1SR_TXERR_Msk   (0x40U)
#define GEM_INTQ1SR_TXCOMPL_Pos (7U)
#define GEM_INTQ1SR_TXCOMPL_Msk (0x80U)
#define GEM_IXR_MGMNT_Pos      (0U)
#define GEM_IXR_MGMNT_Msk      (0x1U)
#define GEM_IXR_FRAMERX_Pos    (1U)
#define GEM_IXR_FRAMERX_Msk    (0x2U)
#define GEM_IXR_RXUSED_Pos     (2U)
#define GEM_IXR_RXUSED_Msk     (0x4U)
#define GEM_IXR_TXUSED_Pos     (3U)
#define GEM_IXR_TXUSED_Msk     (0x8U)
#define GEM_IXR_URUN_Pos       (4U)
#define GEM_IXR_URUN_Msk       (0x10U)
#define GEM_IXR_RETRY_Pos      (5U)
#define GEM_IXR_RETRY_Msk      (0x20U)
#define GEM_IXR_TXCOMPL_Pos    (7U)
#define GEM_IXR_TXCOMPL_Msk    (0x80U)
#define GEM_IXR_USXGMII_Pos    (8U)
#define GEM_IXR_USXGMII_Msk    (0x100U)
#define GEM_IXR_RXOVR_Pos      (10U)
#define GEM_IXR_RXOVR_Msk      (0x400U)
#define GEM_IXR_HRESPNOK_Pos   (11U)
#define GEM_IXR_HRESPNOK_Msk   (0x800U)
#define GEM_IXR_PAUSENZERO_Pos (12U)
#define GEM_IXR_PAUSENZERO_Msk (0x1000U)
#define GEM_IXR_PAUSETX_Pos    (14U)
#define GEM_IXR_PAUSETX_Msk    (0x4000U)
#define GEM_IXR_ALL_Pos        (0U)
#define GEM_IXR_ALL_Msk        (0x7FFFU)
#define GEM_IXR_PTPDRRX_Pos    (18U)
#define GEM_IXR_PTPDRRX_Msk    (0x40000U)
#define GEM_IXR_PTPSRX_Pos     (19U)
#define GEM_IXR_PTPSRX_Msk     (0x80000U)
#define GEM_IXR_PTPDRTX_Pos    (20U)
#define GEM_IXR_PTPDRTX_Msk    (0x100000U)
#define GEM_IXR_PTPSTX_Pos     (21U)
#define GEM_IXR_PTPSTX_Msk     (0x200000U)
#define GEM_IXR_PTPPDRRX_Pos   (22U)
#define GEM_IXR_PTPPDRRX_Msk   (0x400000U)
#define GEM_IXR_PTPPSRX_Pos    (23U)
#define GEM_IXR_PTPPSRX_Msk    (0x800000U)
#define GEM_IXR_PTPPDRTX_Pos   (24U)
#define GEM_IXR_PTPPDRTX_Msk   (0x1000000U)
#define GEM_IXR_PTPPSTX_Pos    (25U)
#define GEM_IXR_PTPPSTX_Msk    (0x2000000U)
#define GEM_PHYMNTNC_PREG_SHFT_MSK (0x12U)
#define GEM_PHYMNTNC_PHAD_SHFT_MSK (0x17U)
#define GEM_PHYMNTNC_DATA_Pos      (0U)
#define GEM_PHYMNTNC_DATA_Msk      (0xFFFU)
#define GEM_PHYMNTNC_REG_Pos       (18U)
#define GEM_PHYMNTNC_REG_Msk       (0x7C0000U)
#define GEM_PHYMNTNC_ADDR_Pos      (23U)
#define GEM_PHYMNTNC_ADDR_Msk      (0xF800000U)
#define GEM_PHYMNTNC_OP_W_Pos      (28U)
#define GEM_PHYMNTNC_OP_W_Msk      (0x10000000U)
#define GEM_PHYMNTNC_OP_R_Pos      (29U)
#define GEM_PHYMNTNC_OP_R_Msk      (0x20000000U)
#define GEM_PHYMNTNC_OP_Msk        (0x40020000U)
#define GEM_RXWM_LOW_SHFT_MSK (0x10U)
#define GEM_RXWM_HIGH_Pos     (0U)
#define GEM_RXWM_HIGH_Msk     (0xFFFFU)
#define GEM_RXWM_LOW_Pos      (16U)
#define GEM_RXWM_LOW_Msk      (0xFFFF0000U)
#define GEM_CMPA_MASK_Pos   (13U)
#define GEM_CMPA_MASK_Msk   (0x3E000U)
#define GEM_CMPA_ENABLE_Pos (18U)
#define GEM_CMPA_ENABLE_Msk (0x40000U)
#define GEM_TXBUF_LEN_Pos   (0U)
#define GEM_TXBUF_LEN_Msk   (0x3FFFU)
#define GEM_TXBUF_LAST_Pos  (15U)
#define GEM_TXBUF_LAST_Msk  (0x8000U)
#define GEM_TXBUF_NOCRC_Pos (16U)
#define GEM_TXBUF_NOCRC_Msk (0x10000U)
#define GEM_TXBUF_TCP_Pos   (26U)
#define GEM_TXBUF_TCP_Msk   (0x4000000U)
#define GEM_TXBUF_EXH_Pos   (27U)
#define GEM_TXBUF_EXH_Msk   (0x8000000U)
#define GEM_TXBUF_URUN_Pos  (28U)
#define GEM_TXBUF_URUN_Msk  (0x10000000U)
#define GEM_TXBUF_RETRY_Pos (29U)
#define GEM_TXBUF_RETRY_Msk (0x20000000U)
#define GEM_TXBUF_WRAP_Pos  (30U)
#define GEM_TXBUF_WRAP_Msk  (0x40000000U)
#define GEM_TXBUF_USED_Pos  (31U)
#define GEM_TXBUF_USED_Msk  (0x80000000U)
#define GEM_RXBUF_NEW_Pos       (0U)
#define GEM_RXBUF_NEW_Msk       (0x1U)
#define GEM_RXBUF_WRAP_Pos      (1U)
#define GEM_RXBUF_WRAP_Msk      (0x2U)
#define GEM_RXBUF_LEN_Pos       (0U)
#define GEM_RXBUF_LEN_Msk       (0x1FFFU)
#define GEM_RXBUF_LEN_JUMBO_Pos (0U)
#define GEM_RXBUF_LEN_JUMBO_Msk (0x3FFFU)
#define GEM_RXBUF_SOF_Pos       (14U)
#define GEM_RXBUF_SOF_Msk       (0x4000U)
#define GEM_RXBUF_EOF_Pos       (15U)
#define GEM_RXBUF_EOF_Msk       (0x8000U)
#define GEM_RXBUF_CFI_Pos       (16U)
#define GEM_RXBUF_CFI_Msk       (0x10000U)
#define GEM_RXBUF_VPRI_Pos      (17U)
#define GEM_RXBUF_VPRI_Msk      (0xE0000U)
#define GEM_RXBUF_PRI_Pos       (20U)
#define GEM_RXBUF_PRI_Msk       (0x100000U)
#define GEM_RXBUF_VLAN_Pos      (21U)
#define GEM_RXBUF_VLAN_Msk      (0x200000U)
#define GEM_RXBUF_IDMATCH_Pos   (22U)
#define GEM_RXBUF_IDMATCH_Msk   (0xC00000U)
#define GEM_RXBUF_IDFOUND_Pos   (24U)
#define GEM_RXBUF_IDFOUND_Msk   (0x1000000U)
#define GEM_RXBUF_EXH_Pos       (27U)
#define GEM_RXBUF_EXH_Msk       (0x8000000U)
#define GEM_RXBUF_UNIHASH_Pos   (29U)
#define GEM_RXBUF_UNIHASH_Msk   (0x20000000U)
#define GEM_RXBUF_MULTIHASH_Pos (30U)
#define GEM_RXBUF_MULTIHASH_Msk (0x40000000U)
#define GEM_RXBUF_BCAST_Pos     (31U)
#define GEM_RXBUF_BCAST_Msk     (0x80000000U)
#define GEM_RXBUF_ADD_Pos       (2U)
#define GEM_RXBUF_ADD_Msk       (0xFFFFFFFCU)

#endif
