#include <stdio.h>

#include "board.h"
#include "dfu_boot.h"
#include "board_rtt.h"
#include "zynq_tick.h"

static void dfu_poll_rtt_trigger(void) {
    static uint8_t state;
    char ch;

    while (board_rtt_read(&ch, 1U) == 1U) {
        if (state == 0U) {
            state = (ch == 'd') ? 1U : 0U;
        } else if (state == 1U) {
            state = (ch == 'f') ? 2U : ((ch == 'd') ? 1U : 0U);
        } else {
            if (ch == 'u') {
                printf("dfu trigger received, rebooting to DFU bootloader...\n");
                tick_mdelay(20U);
                dfu_reboot_to_dfu();
            }
            state = (ch == 'd') ? 1U : 0U;
        }
    }
}

int main(void) {
    uint32_t t_led = 0U;

    board_init();

    printf("hello_dfu running at 0x%08lX\n", (unsigned long)DFU_APP_ADDR);
    printf("type 'dfu' on RTT to reboot into DFU bootloader\n");

    for (;;) {
        dfu_poll_rtt_trigger();

        if ((tick_get() - t_led) >= 500U) {
            t_led = tick_get();
            board_led_toggle();
        }
    }
}
