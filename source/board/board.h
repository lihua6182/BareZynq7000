#ifndef BOARD_H
#define BOARD_H

#include <stdint.h>

#include "regs/usb.h"

#ifndef BOARD_PL_ENABLE
#define BOARD_PL_ENABLE 1
#endif

#if BOARD_PL_ENABLE
#include "board_pl.h"
#endif

#define BOARD_LED_MIO (15U)

#define BOARD_USB               (usb1)
#define USB_ULPI_FIRST_MIO      (40U)
#define USB_ULPI_LAST_MIO       (51U)
#define BOARD_USB_PHY_RESET_MIO (22U)

void board_led_init(void);
void board_led_toggle(void);
void board_init(void);

#endif
