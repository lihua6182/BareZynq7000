#ifndef ZYNQ_REGS_SMC_H
#define ZYNQ_REGS_SMC_H

#include <assert.h>
#include <stddef.h>
#include <stdint.h>

#define SMC_BASE     (0xE1000000U)
struct smc {
    volatile const uint32_t memc_status;
    volatile const uint32_t memif_cfg;
    volatile uint32_t memc_cfg_set;
    volatile uint32_t memc_cfg_clr;
    volatile uint32_t direct_cmd;
    volatile uint32_t set_cycles;
    volatile uint32_t set_opmode;
    uint32_t reserved0;
    volatile uint32_t refresh_period_0;
    volatile uint32_t refresh_period_1;
    uint32_t reserved1[54];
    volatile const uint32_t sram_cycles0_0;
    volatile const uint32_t opmode0_0;
    uint32_t reserved2[6];
    volatile const uint32_t sram_cycles0_1;
    volatile const uint32_t opmode0_1;
    uint32_t reserved3[22];
    volatile const uint32_t nand_cycles1_0;
    volatile const uint32_t opmode1_0;
    uint32_t reserved4[30];
    volatile const uint32_t user_status;
    volatile uint32_t user_config;
    uint32_t reserved5[126];
    volatile const uint32_t ecc_status_1;
    volatile uint32_t ecc_memcfg_1;
    volatile uint32_t ecc_memcommand1_1;
    volatile uint32_t ecc_memcommand2_1;
    volatile const uint32_t ecc_addr0_1;
    volatile uint32_t ecc_addr1_1;
    volatile const uint32_t ecc_value0_1;
    volatile const uint32_t ecc_value1_1;
    volatile const uint32_t ecc_value2_1;
    volatile const uint32_t ecc_value3_1;
};

#define smc     ((struct smc*)SMC_BASE)
#define NAND_REFRESH_PERIOD_0_Pos (0U)
#define NAND_REFRESH_PERIOD_0_Msk (0xFU)
#define NAND_REFRESH_PERIOD_1_Pos (0U)
#define NAND_REFRESH_PERIOD_1_Msk (0xFU)
#define NAND_OPMODE_MW_Pos            (0U)
#define NAND_OPMODE_MW_Msk            (0x3U)
#define NAND_OPMODE_RD_SYNC_Pos       (2U)
#define NAND_OPMODE_RD_SYNC_Msk       (0x4U)
#define NAND_OPMODE_RD_BL_Pos         (3U)
#define NAND_OPMODE_RD_BL_Msk         (0x38U)
#define NAND_OPMODE_WR_SYNC_Pos       (6U)
#define NAND_OPMODE_WR_SYNC_Msk       (0x40U)
#define NAND_OPMODE_WR_BL_Pos         (7U)
#define NAND_OPMODE_WR_BL_Msk         (0x380U)
#define NAND_OPMODE_BAA_Pos           (10U)
#define NAND_OPMODE_BAA_Msk           (0x400U)
#define NAND_OPMODE_ADV_Pos           (11U)
#define NAND_OPMODE_ADV_Msk           (0x800U)
#define NAND_OPMODE_BLS_Pos           (12U)
#define NAND_OPMODE_BLS_Msk           (0x1000U)
#define NAND_OPMODE_BURST_ALIGN_Pos   (13U)
#define NAND_OPMODE_BURST_ALIGN_Msk   (0xE000U)
#define NAND_OPMODE_ADDRESS_Pos       (16U)
#define NAND_OPMODE_ADDRESS_Msk       (0xFF0000U)
#define NAND_OPMODE_ADDRESS_MATCH_Pos (24U)
#define NAND_OPMODE_ADDRESS_MATCH_Msk (0xFF000000U)
#define NAND_ECC_MEMCFG_PAGE_SIZE_Pos                    (0U)
#define NAND_ECC_MEMCFG_PAGE_SIZE_Msk                    (0x3U)
#define NAND_ECC_MEMCFG_ECC_MODE_Pos                     (2U)
#define NAND_ECC_MEMCFG_ECC_MODE_Msk                     (0xCU)
#define NAND_ECC_MEMCFG_ECC_READ_END_Pos                 (4U)
#define NAND_ECC_MEMCFG_ECC_READ_END_Msk                 (0x10U)
#define NAND_ECC_MEMCFG_ECC_JUMP_Pos                     (5U)
#define NAND_ECC_MEMCFG_ECC_JUMP_Msk                     (0x60U)
#define NAND_ECC_MEMCFG_IGNORE_ADD8_Pos                  (7U)
#define NAND_ECC_MEMCFG_IGNORE_ADD8_Msk                  (0x80U)
#define NAND_ECC_MEMCOMMAND1_WR_CMD_Pos                  (0U)
#define NAND_ECC_MEMCOMMAND1_WR_CMD_Msk                  (0xFFU)
#define NAND_ECC_MEMCOMMAND2_WR_COL_CHANGE_Pos           (0U)
#define NAND_ECC_MEMCOMMAND2_WR_COL_CHANGE_Msk           (0xFFU)
#define NAND_ECC_MEMCFG_ECC_INT_PASS_Pos                 (8U)
#define NAND_ECC_MEMCFG_ECC_INT_PASS_Msk                 (0x100U)
#define NAND_ECC_MEMCFG_ECC_INT_ABORT_Pos                (9U)
#define NAND_ECC_MEMCFG_ECC_INT_ABORT_Msk                (0x200U)
#define NAND_ECC_MEMCFG_ECC_EXTRA_BLOCK_Pos              (10U)
#define NAND_ECC_MEMCFG_ECC_EXTRA_BLOCK_Msk              (0x400U)
#define NAND_ECC_MEMCFG_ECC_EXTRA_BLOCK_SIZE_Pos         (11U)
#define NAND_ECC_MEMCFG_ECC_EXTRA_BLOCK_SIZE_Msk         (0x1800U)
#define NAND_ECC_MEMCOMMAND1_RD_CMD_Pos                  (8U)
#define NAND_ECC_MEMCOMMAND1_RD_CMD_Msk                  (0xFF00U)
#define NAND_ECC_MEMCOMMAND2_RD_COL_CHANGE_Pos           (8U)
#define NAND_ECC_MEMCOMMAND2_RD_COL_CHANGE_Msk           (0xFF00U)
#define NAND_ECC_MEMCOMMAND1_RD_CMD_END_Pos              (16U)
#define NAND_ECC_MEMCOMMAND1_RD_CMD_END_Msk              (0xFF0000U)
#define NAND_ECC_MEMCOMMAND2_RD_COL_CHANGE_END_Pos       (16U)
#define NAND_ECC_MEMCOMMAND2_RD_COL_CHANGE_END_Msk       (0xFF0000U)
#define NAND_ECC_MEMCOMMAND2_RD_COL_CHANGE_END_VALID_Pos (16U)
#define NAND_ECC_MEMCOMMAND2_RD_COL_CHANGE_END_VALID_Msk (0xFF0000U)
#define NAND_ECC_VALUE_Pos                               (0U)
#define NAND_ECC_VALUE_Msk                               (0xFFFFFFU)
#define NAND_ECC_MEMCOMMAND1_RD_CMD_END_VALID_Pos        (24U)
#define NAND_ECC_MEMCOMMAND1_RD_CMD_END_VALID_Msk        (0x1000000U)
#define NAND_ECC_VALUE_CORRECT_Pos                       (27U)
#define NAND_ECC_VALUE_CORRECT_Msk                       (0x8000000U)
#define NAND_ECC_VALUE_FAIL_Pos                          (28U)
#define NAND_ECC_VALUE_FAIL_Msk                          (0x10000000U)
#define NAND_ECC_VALUE_READ_Pos                          (29U)
#define NAND_ECC_VALUE_READ_Msk                          (0x20000000U)
#define NAND_ECC_VALUE_VALID_Pos                         (30U)
#define NAND_ECC_VALUE_VALID_Msk                         (0x40000000U)
#define NAND_ECC_VALUE_INT_Pos                           (31U)
#define NAND_ECC_VALUE_INT_Msk                           (0x80000000U)
#define NAND_PERIPH_ID_PART_NUM_Pos    (0U)
#define NAND_PERIPH_ID_PART_NUM_Msk    (0xFFFU)
#define NAND_PERIPH_ID_DESIGNER_ID_Pos (12U)
#define NAND_PERIPH_ID_DESIGNER_ID_Msk (0xFF000U)
#define NAND_PERIPH_ID_REVISION_Pos    (20U)
#define NAND_PERIPH_ID_REVISION_Msk    (0xF00000U)
#define NAND_PERIPH_ID_INTG_CFG_Pos    (24U)
#define NAND_PERIPH_ID_INTG_CFG_Msk    (0x1000000U)
#define NAND_PCELL_ID_Pos (0U)
#define NAND_PCELL_ID_Msk (0xFFU)

#endif
