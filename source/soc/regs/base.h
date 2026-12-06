#ifndef ZYNQ_REGS_BASE_H
#define ZYNQ_REGS_BASE_H

#include <assert.h>
#include <stddef.h>
#include <stdint.h>

#define DDR_BASE        (0x00000000U)
#define OCM_LOW_BASE    (0x00000000U)
#define PL_BASE         (0x40000000U)
#define IOU_PERIPH_BASE (0xE0000000U)
#define LQSPI_BASE      (0xFC000000U)
#define OCM_HIGH_BASE   (0xFFFC0000U)
/* Non-cacheable alias of low OCM; PA must stay below 1 MiB. */
#define OCM_NC_ALIAS_BASE (0xFB100000U)

#endif
