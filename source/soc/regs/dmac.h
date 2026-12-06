#ifndef ZYNQ_REGS_DMAC_H
#define ZYNQ_REGS_DMAC_H

#include <assert.h>
#include <stddef.h>
#include <stdint.h>

#define DMAC_BASE    (0xF8003000U)
#define DMAC_NS_BASE (0xF8004000U)
struct dmac {
    volatile uint32_t ds;
    volatile uint32_t dpc;
    uint32_t reserved0[6];
    volatile uint32_t inten;
    volatile uint32_t es;
    volatile uint32_t intmis;
    volatile uint32_t intclr;
    volatile uint32_t fsrd;
    volatile uint32_t fsrc;
    volatile uint32_t ftm;
    uint32_t reserved1;
    volatile uint32_t ftc0;
    volatile uint32_t ftr1;
    volatile uint32_t ftr2;
    volatile uint32_t ftr3;
    volatile uint32_t ftr4;
    volatile uint32_t ftr5;
    volatile uint32_t ftr6;
    volatile uint32_t ftr7;
    uint32_t reserved2[40];
    volatile uint32_t cs0;
    volatile uint32_t cpc0;
    volatile uint32_t csr1;
    volatile uint32_t cpc1;
    volatile uint32_t csr2;
    volatile uint32_t cpc2;
    volatile uint32_t csr3;
    volatile uint32_t cpc3;
    volatile uint32_t csr4;
    volatile uint32_t cpc4;
    volatile uint32_t csr5;
    volatile uint32_t cpc5;
    volatile uint32_t csr6;
    volatile uint32_t cpc6;
    volatile uint32_t csr7;
    volatile uint32_t cpc7;
    uint32_t reserved3[176];
    volatile uint32_t sar0;
    volatile uint32_t dar0;
    volatile uint32_t ccr0;
    volatile uint32_t lc0_0;
    volatile uint32_t lc1_0;
    uint32_t reserved4[3];
    volatile uint32_t sar1;
    volatile uint32_t dar1;
    volatile uint32_t ccr1;
    volatile uint32_t lc0_1;
    volatile uint32_t lc1_1;
    uint32_t reserved5[3];
    volatile uint32_t sar2;
    volatile uint32_t dar2;
    volatile uint32_t ccr2;
    volatile uint32_t lc0_2;
    volatile uint32_t lc1_2;
    uint32_t reserved6[3];
    volatile uint32_t sar3;
    volatile uint32_t dar3;
    volatile uint32_t ccr3;
    volatile uint32_t lc0_3;
    volatile uint32_t lc1_3;
    uint32_t reserved7[3];
    volatile uint32_t sar4;
    volatile uint32_t dar4;
    volatile uint32_t ccr4;
    volatile uint32_t lc0_4;
    volatile uint32_t lc1_4;
    uint32_t reserved8[3];
    volatile uint32_t sar5;
    volatile uint32_t dar5;
    volatile uint32_t ccr5;
    volatile uint32_t lc0_5;
    volatile uint32_t lc1_5;
    uint32_t reserved9[3];
    volatile uint32_t sar6;
    volatile uint32_t dar6;
    volatile uint32_t ccr6;
    volatile uint32_t lc0_6;
    volatile uint32_t lc1_6;
    uint32_t reserved10[3];
    volatile uint32_t sar7;
    volatile uint32_t dar7;
    volatile uint32_t ccr7;
    volatile uint32_t lc0_7;
    volatile uint32_t lc1_7;
    uint32_t reserved11[515];
    volatile uint32_t dbgstatus;
    volatile uint32_t dbgcmd;
    volatile uint32_t dbginst0;
    volatile uint32_t dbginst1;
    uint32_t reserved12[60];
    volatile uint32_t cr0;
    volatile uint32_t cr1;
    volatile uint32_t cr2;
    volatile uint32_t cr3;
    volatile uint32_t cr4;
    volatile uint32_t crdn;
    uint32_t reserved13[26];
    volatile uint32_t wd;
    uint32_t reserved14[87];
    volatile uint32_t periph_id_0;
    volatile uint32_t periph_id_1;
    volatile uint32_t periph_id_2;
    volatile uint32_t periph_id_3;
    volatile uint32_t pcell_id_0;
    volatile uint32_t pcell_id_1;
    volatile uint32_t pcell_id_2;
    volatile uint32_t pcell_id_3;
};

#define dmac    ((struct dmac*)DMAC_BASE)
#define dmac_ns ((struct dmac*)DMAC_NS_BASE)
#define DMAC_DS_DMA_STATUS_STOPPED (0x0U)
#define DMAC_DS_DMA_STATUS         (0xFU)
#define DMAC_DBGSTATUS_BUSY (0x1U)
#define DMAC_CR1_I_CACHE_LEN_Pos (0U)
#define DMAC_CR1_I_CACHE_LEN_Msk (0x7U)
#define DMAC_CHANNELS_PER_DEV (0x8U)
#define DMAC_INTCLR_ALL_Pos (0U)
#define DMAC_INTCLR_ALL_Msk (0xFFU)

#endif
