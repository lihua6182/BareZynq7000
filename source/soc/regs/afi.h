#ifndef ZYNQ_REGS_AFI_H
#define ZYNQ_REGS_AFI_H

#include <assert.h>
#include <stddef.h>
#include <stdint.h>

#define AFI0_BASE    (0xF8008000U)
#define AFI1_BASE    (0xF8009000U)
#define AFI2_BASE    (0xF800A000U)
#define AFI3_BASE    (0xF800B000U)
struct afi {
    volatile uint32_t afi_rdchan_ctrl;
    volatile uint32_t afi_rdchan_issuingcap;
    volatile uint32_t afi_rdqos;
    volatile uint32_t afi_rddatafifo_level;
    volatile uint32_t afi_rddebug;
    volatile uint32_t afi_wrchan_ctrl;
    volatile uint32_t afi_wrchan_issuingcap;
    volatile uint32_t afi_wrqos;
    volatile uint32_t afi_wrdatafifo_level;
    volatile uint32_t afi_wrdebug;
};

#define afi0    ((struct afi*)AFI0_BASE)
#define afi1    ((struct afi*)AFI1_BASE)
#define afi2    ((struct afi*)AFI2_BASE)
#define afi3    ((struct afi*)AFI3_BASE)

#endif
