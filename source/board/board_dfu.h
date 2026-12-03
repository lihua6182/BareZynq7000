#ifndef BOARD_DFU_H
#define BOARD_DFU_H

#include <stdbool.h>
#include <stdint.h>

#include "zynq_soc.h"

#define DFU_APP_OFFSET  (0x00020000U)
#define DFU_APP_ADDR    (LQSPI_BASE + DFU_APP_OFFSET)
#define DFU_APP_MAGIC   (0x5A444655U) /* "ZDFU" */
#define DFU_HEADER_SIZE (32U)

struct dfu_app_header {
    uint32_t magic;
    uint32_t reserved[7];
};

static_assert(sizeof(struct dfu_app_header) == DFU_HEADER_SIZE,
              "DFU app header must be 32 bytes for VBAR alignment");

bool dfu_trigger_check_and_clear(void);
void dfu_reboot_to_dfu(void);
void dfu_system_reset(void);
bool dfu_app_is_valid(void);
void dfu_jump_to_app(void);

#endif
