#ifndef ZYNQ_REGS_USB_H
#define ZYNQ_REGS_USB_H

#include <assert.h>
#include <stddef.h>
#include <stdint.h>

#define USB0_BASE    (0xE0002000U)
#define USB1_BASE    (0xE0003000U)
struct usb {
    volatile const uint32_t id;
    volatile uint32_t hwgeneral;
    volatile const uint32_t hwhost;
    volatile const uint32_t hwdevice;
    volatile const uint32_t hwtxbuf;
    volatile const uint32_t hwrxbuf;
    uint32_t reserved0[26];
    volatile uint32_t gptimer0ld;
    volatile uint32_t gptimer0ctrl;
    volatile uint32_t gptimer1ld;
    volatile uint32_t gptimer1ctrl;
    volatile uint32_t sbuscfg;
    uint32_t reserved1[27];
    volatile const uint32_t caplength_hciversion;
    volatile const uint32_t hcsparams;
    volatile const uint32_t hccparams;
    uint32_t reserved2[5];
    volatile const uint32_t dciversion;
    volatile const uint32_t dccparams;
    uint32_t reserved3[6];
    volatile uint32_t usbcmd;
    volatile uint32_t usbsts;
    volatile uint32_t usbintr;
    volatile uint32_t frindex;
    uint32_t reserved4;
    volatile uint32_t periodiclistbase_deviceaddr;
    volatile uint32_t asynclistaddr_endpointlistaddr;
    volatile uint32_t ttctrl;
    volatile uint32_t burstsize;
    volatile uint32_t txfilltuning;
    volatile uint32_t txttfilltuning;
    volatile uint32_t ic_usb;
    volatile uint32_t ulpi_viewport;
    uint32_t reserved5;
    volatile uint32_t endptnak;
    volatile uint32_t endptnaken;
    volatile const uint32_t configflag;
    volatile uint32_t portsc1;
    uint32_t reserved6[7];
    volatile uint32_t otgsc;
    volatile uint32_t usbmode;
    volatile uint32_t endptsetupstat;
    volatile uint32_t endptprime;
    volatile uint32_t endptflush;
    volatile uint32_t endptstat;
    volatile uint32_t endptcomplete;
    volatile uint32_t endptctrl0;
    volatile uint32_t endptctrl1;
    volatile uint32_t endptctrl2;
    volatile uint32_t endptctrl3;
    volatile uint32_t endptctrl4;
    volatile uint32_t endptctrl5;
    volatile uint32_t endptctrl6;
    volatile uint32_t endptctrl7;
    volatile uint32_t endptctrl8;
    volatile uint32_t endptctrl9;
    volatile uint32_t endptctrl10;
    volatile uint32_t endptctrl11;
};

#define usb0    ((struct usb*)USB0_BASE)
#define usb1    ((struct usb*)USB1_BASE)

#endif
