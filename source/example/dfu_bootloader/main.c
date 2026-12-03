#include <stdio.h>

#include "board.h"
#include "board_dfu.h"
#include "dfu.h"
#include "usbd_core.h"
#include "zynq_tick.h"
#include "zynq_usb.h"

static bool dfu_usb_phy_wait_ok(void) {
    int st = -1;
    int i;

    for (i = 0; i < 3; i++) {
        st = usb_phy_detect(BOARD_USB);
        if (st == 0) {
            return true;
        }
        if (i < 2) {
            usb_dc_init(0);
        }
    }

    if (st == 1) {
        printf("dfu: USB PHY responded with unexpected VID\n");
    } else {
        printf("dfu: USB ULPI no response\n");
    }
    return false;
}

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

    if (dfu_init(0U, (uintptr_t)BOARD_USB) == 0) {
        (void)dfu_usb_phy_wait_ok();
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
