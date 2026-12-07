#ifndef DFU_IMAGE_H
#define DFU_IMAGE_H

#include <stdint.h>

#include "regs/base.h"

#define DFU_APP_OFFSET  (0x00020000U)
#define DFU_APP_ADDR    (LQSPI_BASE + DFU_APP_OFFSET)
#define DFU_APP_MAGIC   (0x5A444655U) /* "ZDFU" */
#define DFU_HEADER_SIZE (32U)

struct dfu_app_header {
    uint32_t magic;
    uint32_t payload_size;
    uint32_t payload_crc32;
    uint32_t reserved[5];
};

static_assert(sizeof(struct dfu_app_header) == DFU_HEADER_SIZE,
              "DFU app header must be 32 bytes for VBAR alignment");

#endif
