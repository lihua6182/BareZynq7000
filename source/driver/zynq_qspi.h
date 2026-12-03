#ifndef ZYNQ_QSPI_H
#define ZYNQ_QSPI_H

#include <stdint.h>

#include "zynq_soc.h"

#define QSPI_FLASH_PAGE_SIZE   (256U)
#define QSPI_FLASH_SECTOR_SIZE (4096U)
#define QSPI_FLASH_BLOCK_SIZE  (65536U)
#define QSPI_FLASH_MAX_LINEAR  (16U * 1024U * 1024U)

struct qspi_flash_info {
    uint8_t jedec_id[3];
    uint32_t size;
};

int qspi_flash_probe(struct qspi_flash_info* info);
int qspi_flash_erase_sector(uint32_t offset);
int qspi_flash_erase_block(uint32_t offset);
int qspi_flash_program(uint32_t offset, const uint8_t* data, uint32_t len);

#endif
