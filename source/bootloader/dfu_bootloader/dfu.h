#ifndef DFU_BOOTLOADER_DFU_H
#define DFU_BOOTLOADER_DFU_H

#include <stdbool.h>
#include <stdint.h>

int dfu_init(uint8_t busid, uintptr_t reg_base);
bool dfu_reset_requested(void);

#endif
