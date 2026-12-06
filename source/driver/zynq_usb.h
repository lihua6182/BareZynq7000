#ifndef ZYNQ_USB_H
#define ZYNQ_USB_H

#include <stdint.h>

#include "regs/usb.h"

int usb_ulpi_read_reg(struct usb* dev, uint8_t addr, uint8_t* val);
int usb_phy_detect(struct usb* dev);

#endif
