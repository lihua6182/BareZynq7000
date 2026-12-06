#ifndef DFU_BOOT_H
#define DFU_BOOT_H

#include <stdbool.h>

#include "dfu_image.h"

bool dfu_trigger_check_and_clear(void);
void dfu_reboot_to_dfu(void);
void dfu_system_reset(void);
bool dfu_app_is_valid(void);
void dfu_jump_to_app(void);

#endif
