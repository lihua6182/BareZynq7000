#ifndef ZYNQ_SOC_H
#define ZYNQ_SOC_H

#include <assert.h>
#include <stddef.h>

#include "zynq_common.h"

#include "regs/base.h"
#include "regs/qspi.h"
#include "regs/afi.h"
#include "regs/can.h"
#include "regs/ddrc.h"
#include "regs/devcfg.h"
#include "regs/dmac.h"
#include "regs/gem.h"
#include "regs/gic.h"
#include "regs/gpio.h"
#include "regs/i2c.h"
#include "regs/l2c.h"
#include "regs/mpcore.h"
#include "regs/ocm.h"
#include "regs/sdio.h"
#include "regs/slcr.h"
#include "regs/smc.h"
#include "regs/spi.h"
#include "regs/swdt.h"
#include "regs/ttc.h"
#include "regs/uart.h"
#include "regs/usb.h"
#include "regs/xadc.h"

void* soc_ocm_nc_alias(const void* addr);

#endif
