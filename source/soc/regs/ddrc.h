#ifndef ZYNQ_REGS_DDRC_H
#define ZYNQ_REGS_DDRC_H

#include <assert.h>
#include <stddef.h>
#include <stdint.h>

#define DDRC_BASE    (0xF8006000U)
struct ddrc {
    volatile uint32_t ddrc_ctrl;
    volatile uint32_t two_rank_cfg;
    volatile uint32_t hpr;
    volatile uint32_t lpr;
    volatile uint32_t wr_reg;
    volatile uint32_t dram_param_reg0;
    volatile uint32_t dram_param_reg1;
    volatile uint32_t dram_param_reg2;
    volatile uint32_t dram_param_reg3;
    volatile uint32_t dram_param_reg4;
    volatile uint32_t dram_init_param;
    volatile uint32_t dram_emr;
    volatile uint32_t dram_emr_mr;
    volatile uint32_t dram_burst8_rdwr;
    volatile uint32_t dram_disable_dq;
    volatile uint32_t dram_addr_map_bank;
    volatile uint32_t dram_addr_map_col;
    volatile uint32_t dram_addr_map_row;
    volatile uint32_t dram_odt;
    volatile uint32_t phy_dbg;
    volatile uint32_t phy_cmd_timeout_rddata_cpt;
    volatile const uint32_t mode_sts;
    volatile uint32_t dll_calib;
    volatile uint32_t odt_delay_hold;
    volatile uint32_t ctrl_reg1;
    volatile uint32_t ctrl_reg2;
    volatile uint32_t ctrl_reg3;
    volatile uint32_t ctrl_reg4;
    uint32_t reserved1[2];
    volatile uint32_t ctrl_reg5;
    volatile uint32_t ctrl_reg6;
    uint32_t reserved2[8];
    volatile uint32_t che_refresh_timer01;
    volatile uint32_t che_t_zq;
    volatile uint32_t che_t_zq_short_interval;
    volatile uint32_t deep_pwrdwn;
    volatile uint32_t reg_2c;
    volatile uint32_t reg_2d;
    volatile uint32_t dfi_timing;
    uint32_t reserved3[2];
    volatile uint32_t che_ecc_control;
    volatile uint32_t che_corr_ecc_log;
    volatile const uint32_t che_corr_ecc_addr;
    volatile const uint32_t che_corr_ecc_data_31_0;
    volatile const uint32_t che_corr_ecc_data_63_32;
    volatile const uint32_t che_corr_ecc_data_71_64;
    volatile uint32_t che_uncorr_ecc_log;
    volatile const uint32_t che_uncorr_ecc_addr;
    volatile const uint32_t che_uncorr_ecc_data_31_0;
    volatile const uint32_t che_uncorr_ecc_data_63_32;
    volatile const uint32_t che_uncorr_ecc_data_71_64;
    volatile uint32_t che_ecc_stats;
    volatile uint32_t ecc_scrub;
    volatile const uint32_t che_ecc_corr_bit_mask_31_0;
    volatile const uint32_t che_ecc_corr_bit_mask_63_32;
    uint32_t reserved4[5];
    volatile uint32_t phy_rcvr_enable;
    volatile uint32_t phy_config0;
    volatile uint32_t phy_config1;
    volatile uint32_t phy_config2;
    volatile uint32_t phy_config3;
    uint32_t reserved5;
    volatile uint32_t phy_init_ratio0;
    volatile uint32_t phy_init_ratio1;
    volatile uint32_t phy_init_ratio2;
    volatile uint32_t phy_init_ratio3;
    uint32_t reserved6;
    volatile uint32_t phy_rd_dqs_cfg0;
    volatile uint32_t phy_rd_dqs_cfg1;
    volatile uint32_t phy_rd_dqs_cfg2;
    volatile uint32_t phy_rd_dqs_cfg3;
    uint32_t reserved7;
    volatile uint32_t phy_wr_dqs_cfg0;
    volatile uint32_t phy_wr_dqs_cfg1;
    volatile uint32_t phy_wr_dqs_cfg2;
    volatile uint32_t phy_wr_dqs_cfg3;
    uint32_t reserved8;
    volatile uint32_t phy_we_cfg0;
    volatile uint32_t phy_we_cfg1;
    volatile uint32_t phy_we_cfg2;
    volatile uint32_t phy_we_cfg3;
    uint32_t reserved9;
    volatile uint32_t wr_data_slv0;
    volatile uint32_t wr_data_slv1;
    volatile uint32_t wr_data_slv2;
    volatile uint32_t wr_data_slv3;
    uint32_t reserved10;
    volatile uint32_t reg_64;
    volatile uint32_t reg_65;
    uint32_t reserved11[3];
    volatile const uint32_t reg69_6a0;
    volatile uint32_t reg69_6a1;
    uint32_t reserved12;
    volatile const uint32_t reg6c_6d2;
    volatile const uint32_t reg6c_6d3;
    volatile const uint32_t reg6e_710;
    volatile uint32_t reg6e_711;
    volatile uint32_t reg6e_712;
    volatile uint32_t reg6e_713;
    uint32_t reserved13;
    volatile const uint32_t phy_dll_sts0;
    volatile uint32_t phy_dll_sts1;
    volatile uint32_t phy_dll_sts2;
    volatile uint32_t phy_dll_sts3;
    uint32_t reserved14;
    volatile uint32_t dll_lock_sts;
    volatile const uint32_t phy_ctrl_sts;
    volatile const uint32_t phy_ctrl_sts_reg2;
    uint32_t reserved15[5];
    volatile const uint32_t axi_id;
    volatile uint32_t page_mask;
    volatile uint32_t axi_priority_wr_port0;
    uint32_t reserved16[3];
    volatile uint32_t axi_priority_rd_port0;
    uint32_t reserved17[30];
    volatile uint32_t excl_access_cfg0;
    volatile uint32_t excl_access_cfg1;
    volatile uint32_t excl_access_cfg2;
    volatile uint32_t excl_access_cfg3;
    volatile const uint32_t mode_reg_read;
    volatile uint32_t lpddr_ctrl0;
    volatile uint32_t lpddr_ctrl1;
    volatile uint32_t lpddr_ctrl2;
    volatile uint32_t lpddr_ctrl3;
};

#define ddrc    ((struct ddrc*)DDRC_BASE)

#endif
