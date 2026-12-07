#include <stdio.h>

#include "board.h"
#include "dfu_boot.h"
#include "dfu.h"
#include "usbd_core.h"
#include "zynq_tick.h"

int main(void) {
    uint32_t t_led = 0U;

    board_init();

    if (dfu_trigger_check_and_clear()) {
        printf("dfu: software trigger detected, entering DFU mode\n");
    } else if (dfu_app_is_valid()) {
        printf("dfu: booting app at 0x%08lX\n", (unsigned long)DFU_APP_ADDR);
        dfu_jump_to_app();
    } else {
        printf("dfu: no valid app at 0x%08lX, entering DFU mode\n",
               (unsigned long)DFU_APP_ADDR);
    }

    if (dfu_init(0U, (uintptr_t)BOARD_USB) != 0) {
        printf("dfu: initialization failed\n");
    }

    for (;;) {
        if (dfu_reset_requested()) {
            printf("dfu: manifest done, rebooting...\n");
            tick_mdelay(50U);
            usbd_deinitialize(0U);
            tick_mdelay(20U);
            dfu_system_reset();
        }

        if ((tick_get() - t_led) >= 200U) {
            t_led = tick_get();
            board_led_toggle();
        }
    }
}
