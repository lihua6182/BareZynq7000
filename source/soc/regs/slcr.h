#ifndef ZYNQ_REGS_SLCR_H
#define ZYNQ_REGS_SLCR_H

#include <assert.h>
#include <stddef.h>
#include <stdint.h>

#define SLCR_BASE    (0xF8000000U)
struct slcr {
    volatile uint32_t scl;
    volatile uint32_t lock;
    volatile uint32_t unlock;
    volatile const uint32_t locksta;
    uint32_t reserved0[60];
    volatile uint32_t arm_pll_ctrl;
    volatile uint32_t ddr_pll_ctrl;
    volatile uint32_t io_pll_ctrl;
    volatile const uint32_t pll_status;
    volatile uint32_t arm_pll_cfg;
    volatile uint32_t ddr_pll_cfg;
    volatile uint32_t io_pll_cfg;
    uint32_t reserved1;
    volatile uint32_t arm_clk_ctrl;
    volatile uint32_t ddr_clk_ctrl;
    volatile uint32_t dci_clk_ctrl;
    volatile uint32_t aper_clk_ctrl;
    volatile uint32_t usb0_clk_ctrl;
    volatile uint32_t usb1_clk_ctrl;
    volatile uint32_t gem0_rclk_ctrl;
    volatile uint32_t gem1_rclk_ctrl;
    volatile uint32_t gem0_clk_ctrl;
    volatile uint32_t gem1_clk_ctrl;
    volatile uint32_t smc_clk_ctrl;
    volatile uint32_t lqspi_clk_ctrl;
    volatile uint32_t sdio_clk_ctrl;
    volatile uint32_t uart_clk_ctrl;
    volatile uint32_t spi_clk_ctrl;
    volatile uint32_t can_clk_ctrl;
    volatile uint32_t can_mioclk_ctrl;
    volatile uint32_t dbg_clk_ctrl;
    volatile uint32_t pcap_clk_ctrl;
    volatile uint32_t topsw_clk_ctrl;
    volatile uint32_t fpga0_clk_ctrl;
    volatile uint32_t fpga0_thr_ctrl;
    volatile uint32_t fpga0_thr_cnt;
    volatile const uint32_t fpga0_thr_sta;
    volatile uint32_t fpga1_clk_ctrl;
    volatile uint32_t fpga1_thr_ctrl;
    volatile uint32_t fpga1_thr_cnt;
    volatile const uint32_t fpga1_thr_sta;
    volatile uint32_t fpga2_clk_ctrl;
    volatile uint32_t fpga2_thr_ctrl;
    volatile uint32_t fpga2_thr_cnt;
    volatile const uint32_t fpga2_thr_sta;
    volatile uint32_t fpga3_clk_ctrl;
    volatile uint32_t fpga3_thr_ctrl;
    volatile uint32_t fpga3_thr_cnt;
    volatile const uint32_t fpga3_thr_sta;
    uint32_t reserved2[5];
    volatile uint32_t clk_621_true;
    uint32_t reserved3[14];
    volatile uint32_t pss_rst_ctrl;
    volatile uint32_t ddr_rst_ctrl;
    volatile uint32_t topsw_rst_ctrl;
    volatile uint32_t dmac_rst_ctrl;
    volatile uint32_t usb_rst_ctrl;
    volatile uint32_t gem_rst_ctrl;
    volatile uint32_t sdio_rst_ctrl;
    volatile uint32_t spi_rst_ctrl;
    volatile uint32_t can_rst_ctrl;
    volatile uint32_t i2c_rst_ctrl;
    volatile uint32_t uart_rst_ctrl;
    volatile uint32_t gpio_rst_ctrl;
    volatile uint32_t lqspi_rst_ctrl;
    volatile uint32_t smc_rst_ctrl;
    volatile uint32_t ocm_rst_ctrl;
    uint32_t reserved4;
    volatile uint32_t fpga_rst_ctrl;
    volatile uint32_t a9_cpu_rst_ctrl;
    uint32_t reserved5;
    volatile uint32_t rs_awdt_ctrl;
    uint32_t reserved6[2];
    volatile uint32_t reboot_status;
    volatile uint32_t boot_mode;
    uint32_t reserved7[40];
    volatile uint32_t apu_ctrl;
    volatile uint32_t wdt_clk_sel;
    uint32_t reserved8[78];
    volatile uint32_t tz_dma_ns;
    volatile uint32_t tz_dma_irq_ns;
    volatile uint32_t tz_dma_periph_ns;
    uint32_t reserved9[57];
    volatile const uint32_t pss_idcode;
    uint32_t reserved10[51];
    volatile uint32_t ddr_urgent;
    uint32_t reserved11[2];
    volatile uint32_t ddr_cal_start;
    uint32_t reserved12;
    volatile uint32_t ddr_ref_start;
    volatile uint32_t ddr_cmd_sta;
    volatile uint32_t ddr_urgent_sel;
    volatile uint32_t ddr_dfi_status;
    uint32_t reserved13[55];
    volatile uint32_t mio_pin_00;
    volatile uint32_t mio_pin_01;
    volatile uint32_t mio_pin_02;
    volatile uint32_t mio_pin_03;
    volatile uint32_t mio_pin_04;
    volatile uint32_t mio_pin_05;
    volatile uint32_t mio_pin_06;
    volatile uint32_t mio_pin_07;
    volatile uint32_t mio_pin_08;
    volatile uint32_t mio_pin_09;
    volatile uint32_t mio_pin_10;
    volatile uint32_t mio_pin_11;
    volatile uint32_t mio_pin_12;
    volatile uint32_t mio_pin_13;
    volatile uint32_t mio_pin_14;
    volatile uint32_t mio_pin_15;
    volatile uint32_t mio_pin_16;
    volatile uint32_t mio_pin_17;
    volatile uint32_t mio_pin_18;
    volatile uint32_t mio_pin_19;
    volatile uint32_t mio_pin_20;
    volatile uint32_t mio_pin_21;
    volatile uint32_t mio_pin_22;
    volatile uint32_t mio_pin_23;
    volatile uint32_t mio_pin_24;
    volatile uint32_t mio_pin_25;
    volatile uint32_t mio_pin_26;
    volatile uint32_t mio_pin_27;
    volatile uint32_t mio_pin_28;
    volatile uint32_t mio_pin_29;
    volatile uint32_t mio_pin_30;
    volatile uint32_t mio_pin_31;
    volatile uint32_t mio_pin_32;
    volatile uint32_t mio_pin_33;
    volatile uint32_t mio_pin_34;
    volatile uint32_t mio_pin_35;
    volatile uint32_t mio_pin_36;
    volatile uint32_t mio_pin_37;
    volatile uint32_t mio_pin_38;
    volatile uint32_t mio_pin_39;
    volatile uint32_t mio_pin_40;
    volatile uint32_t mio_pin_41;
    volatile uint32_t mio_pin_42;
    volatile uint32_t mio_pin_43;
    volatile uint32_t mio_pin_44;
    volatile uint32_t mio_pin_45;
    volatile uint32_t mio_pin_46;
    volatile uint32_t mio_pin_47;
    volatile uint32_t mio_pin_48;
    volatile uint32_t mio_pin_49;
    volatile uint32_t mio_pin_50;
    volatile uint32_t mio_pin_51;
    volatile uint32_t mio_pin_52;
    volatile uint32_t mio_pin_53;
    uint32_t reserved14[11];
    volatile uint32_t mio_loopback;
    uint32_t reserved15;
    volatile uint32_t mio_mst_tri0;
    volatile uint32_t mio_mst_tri1;
    uint32_t reserved16[7];
    volatile uint32_t sd0_wp_cd_sel;
    volatile uint32_t sd1_wp_cd_sel;
    uint32_t reserved17[50];
    volatile uint32_t lvl_shftr_en;
    uint32_t reserved18[3];
    volatile uint32_t ocm_cfg;
    uint32_t reserved19[66];
    volatile uint32_t l2c_ram;
    uint32_t reserved20[56];
    volatile uint32_t gpiob_ctrl;
    volatile uint32_t gpiob_cfg_cmos18;
    volatile uint32_t gpiob_cfg_cmos25;
    volatile uint32_t gpiob_cfg_cmos33;
    uint32_t reserved21;
    volatile uint32_t gpiob_cfg_hstl;
    volatile uint32_t gpiob_drvr_bias_ctrl;
    uint32_t reserved22[9];
    volatile uint32_t ddriob_addr0;
    volatile uint32_t ddriob_addr1;
    volatile uint32_t ddriob_data0;
    volatile uint32_t ddriob_data1;
    volatile uint32_t ddriob_diff0;
    volatile uint32_t ddriob_diff1;
    volatile uint32_t ddriob_clock;
    volatile uint32_t ddriob_drive_slew_addr;
    volatile uint32_t ddriob_drive_slew_data;
    volatile uint32_t ddriob_drive_slew_diff;
    volatile uint32_t ddriob_drive_slew_clock;
    volatile uint32_t ddriob_ddr_ctrl;
    volatile uint32_t ddriob_dci_ctrl;
    volatile uint32_t ddriob_dci_status;
};

#define slcr    ((struct slcr*)SLCR_BASE)
#define SLCR_LOCK_KEY   (0x767BU)
#define SLCR_UNLOCK_KEY (0xDF0DU)
#define MIO_PIN_OPT_DIS_RCVR       (1U << 13)
#define MIO_PIN_OPT_ENA_PULLUP     (1U << 12)
#define MIO_PIN_OPT_IO_HSTL        (4U << 9)
#define MIO_PIN_OPT_IO_CMOS_3V3    (3U << 9)
#define MIO_PIN_OPT_IO_CMOS_2V5    (2U << 9)
#define MIO_PIN_OPT_IO_CMOS_1V8    (1U << 9)
#define MIO_PIN_OPT_ENA_SPEED_FAST (1U << 8)
#define MIO_PIN_OPT_LVL37_MUX      (7U << 5)
#define MIO_PIN_OPT_LVL36_MUX      (6U << 5)
#define MIO_PIN_OPT_LVL35_MUX      (5U << 5)
#define MIO_PIN_OPT_LVL34_MUX      (4U << 5)
#define MIO_PIN_OPT_LVL33_MUX      (3U << 5)
#define MIO_PIN_OPT_LVL32_MUX      (2U << 5)
#define MIO_PIN_OPT_LVL31_MUX      (1U << 5)
#define MIO_PIN_OPT_LVL30_MUX      (0U << 5)
#define MIO_PIN_OPT_LVL23_MUX      (3U << 3)
#define MIO_PIN_OPT_LVL22_MUX      (2U << 3)
#define MIO_PIN_OPT_LVL21_MUX      (1U << 3)
#define MIO_PIN_OPT_LVL20_MUX      (0U << 3)
#define MIO_PIN_OPT_LVL12_MUX      (1U << 2)
#define MIO_PIN_OPT_LVL11_MUX      (1U << 2)
#define MIO_PIN_OPT_LVL10_MUX      (0U << 2)
#define MIO_PIN_OPT_LVL01_MUX      (1U << 1)
#define MIO_PIN_OPT_LVL00_MUX      (0U << 1)

#endif
