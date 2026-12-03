#include "dfu.h"

#include <stdio.h>
#include <string.h>

#include "board_dfu.h"
#include "usbd_core.h"
#include "usbd_dfu.h"
#include "zynq_cache.h"
#include "zynq_qspi.h"

#define DFU_USBD_VID       (0xFFFFU)
#define DFU_USBD_PID       (0xDF11U)
#define DFU_USBD_MAX_POWER (100U)

#define DFU_XFER_SIZE  (CONFIG_USBDEV_REQUEST_BUFFER_LEN)
#define DFU_ERASE_SIZE (QSPI_FLASH_BLOCK_SIZE)

#define DFU_USB_CONFIG_SIZE (9U + 9U + 9U)
#define DFU_MSOS_VENDOR_CODE (0x17U)

static const uint8_t dfu_msos_string[] = {
    USB_MSOSV1_STRING_DESCRIPTOR_INIT(DFU_MSOS_VENDOR_CODE)};

static const uint8_t dfu_msos_compat_id[] = {
    USB_MSOSV1_COMP_ID_HEADER_DESCRIPTOR_INIT(1),
    USB_MSOSV1_COMP_ID_FUNCTION_WINUSB_DESCRIPTOR_INIT(0),
};

static const uint8_t dfu_msos_if0_prop[142] = {
    0x8E, 0x00, 0x00, 0x00,
    0x00, 0x01,
    0x05, 0x00,
    0x01, 0x00,
    0x84, 0x00, 0x00, 0x00,
    0x01, 0x00, 0x00, 0x00,
    0x28, 0x00,
    'D',  0x00, 'e',  0x00, 'v',  0x00, 'i',  0x00, 'c',  0x00,
    'e',  0x00, 'I',  0x00, 'n',  0x00, 't',  0x00, 'e',  0x00,
    'r',  0x00, 'f',  0x00, 'a',  0x00, 'c',  0x00, 'e',  0x00,
    'G',  0x00, 'U',  0x00, 'I',  0x00, 'D',  0x00, 0x00, 0x00,
    0x4E, 0x00, 0x00, 0x00,
    '{',  0x00, '7',  0x00, 'A',  0x00, '3',  0x00, 'E',  0x00,
    '9',  0x00, 'C',  0x00, '1',  0x00, '2',  0x00, '-',  0x00,
    '4',  0x00, 'F',  0x00, '5',  0x00, 'B',  0x00, '-',  0x00,
    '4',  0x00, 'D',  0x00, '1',  0x00, 'A',  0x00, '-',  0x00,
    '8',  0x00, 'B',  0x00, '6',  0x00, '2',  0x00, '-',  0x00,
    '9',  0x00, 'E',  0x00, '0',  0x00, 'A',  0x00, '4',  0x00,
    'C',  0x00, '7',  0x00, 'D',  0x00, '3',  0x00, 'F',  0x00,
    '1',  0x00, '1',  0x00, '}',  0x00, 0x00, 0x00,
};

static const uint8_t* dfu_msos_props[] = {dfu_msos_if0_prop};

static const struct usb_msosv1_descriptor dfu_msosv1_desc = {
    .string = dfu_msos_string,
    .vendor_code = DFU_MSOS_VENDOR_CODE,
    .compat_id = dfu_msos_compat_id,
    .comp_id_property = dfu_msos_props,
};

static char dfu_flash_desc_str[96];
static struct qspi_flash_info dfu_flash;
static uint32_t dfu_addr = DFU_APP_ADDR;
static volatile bool dfu_pending_reset;
static struct usbd_interface dfu_intf;

/* Debugger-readable: non-cacheable so reads are current. */
struct dfu_diag {
    volatile uint32_t chunks;
    volatile uint32_t ok;
    volatile uint32_t rc;
    volatile uint32_t last_addr;
    volatile uint32_t last_len;
};

__attribute__((section(".no_cache_ram"))) volatile struct dfu_diag dfu_diag;

static const uint8_t dfu_device_desc[] = {USB_DEVICE_DESCRIPTOR_INIT(
    USB_2_0, 0x00, 0x00, 0x00, DFU_USBD_VID, DFU_USBD_PID, 0x0200, 0x01)};

static const uint8_t dfu_config_desc[] = {
    USB_CONFIG_DESCRIPTOR_INIT(DFU_USB_CONFIG_SIZE, 0x01, 0x01,
                               USB_CONFIG_BUS_POWERED, DFU_USBD_MAX_POWER),
    USB_INTERFACE_DESCRIPTOR_INIT(0x00, 0x00, 0x00,
                                  USB_DEVICE_CLASS_APP_SPECIFIC,
                                  DFU_SUBCLASS_DFU, DFU_PROTOCOL_DFU, 0x04),
    0x09,
    DFU_FUNC_DESC,
    (DFU_ATTR_WILL_DETACH | DFU_ATTR_CAN_UPLOAD | DFU_ATTR_CAN_DNLOAD),
    WBVAL(0x00FF),
    WBVAL(DFU_XFER_SIZE),
    WBVAL(DFUSE_VERSION),
};

static const uint8_t dfu_device_qualifier[] = {
    0x0A, USB_DESCRIPTOR_TYPE_DEVICE_QUALIFIER,
    0x00, 0x02,
    0x00, 0x00,
    0x00, 0x40,
    0x00, 0x00,
};

static const char* dfu_strings[] = {
    (const char[]){0x09, 0x04}, /* LangID */
    "BareZynq7000",             /* Manufacturer */
    "Zynq7000 DFU Bootloader",  /* Product */
    "000000000001",             /* Serial */
    dfu_flash_desc_str,         /* Alt 0: QSPI Flash DfuSe layout */
};

static const uint8_t* dfu_device_desc_cb(uint8_t speed) {
    (void)speed;
    return dfu_device_desc;
}

static const uint8_t* dfu_config_desc_cb(uint8_t speed) {
    (void)speed;
    return dfu_config_desc;
}

static const uint8_t* dfu_device_qualifier_cb(uint8_t speed) {
    (void)speed;
    return dfu_device_qualifier;
}

static const char* dfu_string_desc_cb(uint8_t speed, uint8_t index) {
    (void)speed;
    if (index >= (sizeof(dfu_strings) / sizeof(dfu_strings[0]))) {
        return NULL;
    }
    return dfu_strings[index];
}

static const struct usb_descriptor dfu_descriptor = {
    .device_descriptor_callback = dfu_device_desc_cb,
    .config_descriptor_callback = dfu_config_desc_cb,
    .device_quality_descriptor_callback = dfu_device_qualifier_cb,
    .string_descriptor_callback = dfu_string_desc_cb,
    .msosv1_descriptor = &dfu_msosv1_desc,
};

static uint32_t dfu_read_le32(const uint8_t* p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8U) | ((uint32_t)p[2] << 16U) |
           ((uint32_t)p[3] << 24U);
}

static void dfu_usb_event_handler(uint8_t busid, uint8_t event) {
    (void)busid;

    switch (event) {
        case USBD_EVENT_CONFIGURED:
            printf("dfu: usb configured\n");
            break;
        case USBD_EVENT_RESET:
            dfu_addr = DFU_APP_ADDR;
            break;
        case USBD_EVENT_DISCONNECTED:
            printf("dfu: usb disconnected\n");
            break;
        default:
            break;
    }
}

static int dfu_erase_at(uint32_t addr) {
    uint32_t flash_end = LQSPI_BASE + dfu_flash.size;
    uint32_t offset;

    if ((addr < DFU_APP_ADDR) || (addr >= flash_end)) {
        printf("dfu: erase addr 0x%08lX out of range\n", (unsigned long)addr);
        usbd_dfu_set_status(0U, DFU_STATUS_ERR_ADDRESS);
        return -1;
    }

    offset = (addr - LQSPI_BASE) & ~(DFU_ERASE_SIZE - 1U);
    if ((offset < DFU_APP_OFFSET) ||
        ((offset + DFU_ERASE_SIZE) > dfu_flash.size)) {
        usbd_dfu_set_status(0U, DFU_STATUS_ERR_ADDRESS);
        return -1;
    }

    if (qspi_flash_erase_block(offset) != 0) {
        printf("dfu: erase failed at 0x%08lX\n",
               (unsigned long)(LQSPI_BASE + offset));
        usbd_dfu_set_status(0U, DFU_STATUS_ERR_ERASE);
        return -1;
    }

    return 0;
}

static int dfu_mass_erase_app(void) {
    uint32_t offset;

    for (offset = DFU_APP_OFFSET; (offset + DFU_ERASE_SIZE) <= dfu_flash.size;
         offset += DFU_ERASE_SIZE) {
        if (qspi_flash_erase_block(offset) != 0) {
            printf("dfu: mass erase failed at 0x%08lX\n",
                   (unsigned long)(LQSPI_BASE + offset));
            usbd_dfu_set_status(0U, DFU_STATUS_ERR_ERASE);
            return -1;
        }
    }

    return 0;
}

void usbd_dfu_begin_load(void) {}

void usbd_dfu_end_load(void) { printf("dfu: transfer complete\n"); }

void usbd_dfu_reset(void) { dfu_pending_reset = true; }

int usbd_dfu_write(uint16_t value, const uint8_t* data, uint16_t length) {
    uint32_t flash_end = LQSPI_BASE + dfu_flash.size;

    if (dfu_flash.size <= DFU_APP_OFFSET) {
        usbd_dfu_set_status(0U, DFU_STATUS_ERR_TARGET);
        return -1;
    }

    if (value == 0U) {
        if (length == 0U) {
            usbd_dfu_set_status(0U, DFU_STATUS_ERR_STALLEDPKT);
            return -1;
        }

        if (data[0] == DFU_SPECIAL_CMD_SET_ADDRESS_POINTER) {
            uint32_t addr;

            if (length < 5U) {
                usbd_dfu_set_status(0U, DFU_STATUS_ERR_STALLEDPKT);
                return -1;
            }
            addr = dfu_read_le32(&data[1]);
            if ((addr < DFU_APP_ADDR) || (addr >= flash_end)) {
                printf("dfu: set addr 0x%08lX out of range\n",
                       (unsigned long)addr);
                usbd_dfu_set_status(0U, DFU_STATUS_ERR_ADDRESS);
                return -1;
            }
            dfu_addr = addr;
            return 0;
        }

        if (data[0] == DFU_SPECIAL_CMD_ERASE) {
            if (length == 1U) {
                return dfu_mass_erase_app();
            }
            if (length < 5U) {
                usbd_dfu_set_status(0U, DFU_STATUS_ERR_STALLEDPKT);
                return -1;
            }
            return dfu_erase_at(dfu_read_le32(&data[1]));
        }

        usbd_dfu_set_status(0U, DFU_STATUS_ERR_STALLEDPKT);
        return -1;
    }

    if (value >= 2U) {
        uint32_t block_off = (uint32_t)(value - 2U) * (uint32_t)DFU_XFER_SIZE;
        uint32_t addr = dfu_addr + block_off;
        uint32_t offset;
        int rc;

        dfu_diag.last_addr = addr;
        dfu_diag.last_len = length;
        dfu_diag.chunks++;

        if ((addr < dfu_addr) || (addr < DFU_APP_ADDR) || (addr >= flash_end)) {
            dfu_diag.rc = 1U;
            usbd_dfu_set_status(0U, DFU_STATUS_ERR_ADDRESS);
            return -1;
        }

        offset = addr - LQSPI_BASE;
        if (((uint32_t)length > dfu_flash.size) ||
            (offset > (dfu_flash.size - (uint32_t)length))) {
            dfu_diag.rc = 2U;
            usbd_dfu_set_status(0U, DFU_STATUS_ERR_ADDRESS);
            return -1;
        }

        rc = qspi_flash_program(offset, data, length);
        if (rc != 0) {
            dfu_diag.rc = 0x80U | (uint32_t)(-rc);
            printf("dfu: program failed at 0x%08lX (rc %d)\n",
                   (unsigned long)addr, rc);
            usbd_dfu_set_status(0U, DFU_STATUS_ERR_PROG);
            return -1;
        }
        dfu_diag.ok++;

        return 0;
    }

    usbd_dfu_set_status(0U, DFU_STATUS_ERR_STALLEDPKT);
    return -1;
}

int usbd_dfu_read(uint16_t value, uint8_t* data, uint16_t length,
                  uint16_t* actual_length) {
    uint32_t flash_end = LQSPI_BASE + dfu_flash.size;
    uint32_t block_off;
    uint32_t addr;
    uint32_t rem;
    uint16_t take;

    if ((dfu_flash.size <= DFU_APP_OFFSET) || (value < 2U)) {
        usbd_dfu_set_status(0U, DFU_STATUS_ERR_ADDRESS);
        return -1;
    }

    block_off = (uint32_t)(value - 2U) * (uint32_t)DFU_XFER_SIZE;
    addr = dfu_addr + block_off;
    if ((addr < dfu_addr) || (addr < DFU_APP_ADDR)) {
        usbd_dfu_set_status(0U, DFU_STATUS_ERR_ADDRESS);
        return -1;
    }

    if (addr >= flash_end) {
        *actual_length = 0U;
        return 0;
    }

    rem = flash_end - addr;
    take = (rem < (uint32_t)length) ? (uint16_t)rem : length;

    cache_invalidate((const void*)(uintptr_t)addr, take);
    memcpy(data, (const void*)(uintptr_t)addr, take);
    *actual_length = take;
    return 0;
}

bool dfu_reset_requested(void) { return dfu_pending_reset; }

int dfu_init(uint8_t busid, uintptr_t reg_base) {
    uint32_t app_size;
    uint32_t block_count;

    if (qspi_flash_probe(&dfu_flash) != 0) {
        printf("dfu: qspi flash probe failed\n");
        return -1;
    }
    if (dfu_flash.size <= DFU_APP_OFFSET) {
        printf("dfu: flash too small (%lu bytes)\n",
               (unsigned long)dfu_flash.size);
        return -1;
    }

    app_size = dfu_flash.size - DFU_APP_OFFSET;
    block_count = app_size / DFU_ERASE_SIZE;

    (void)snprintf(dfu_flash_desc_str, sizeof(dfu_flash_desc_str),
                   "@QSPI Flash /0x%08lX/%lu*%luKg",
                   (unsigned long)DFU_APP_ADDR, (unsigned long)block_count,
                   (unsigned long)(DFU_ERASE_SIZE / 1024U));

    printf("dfu: qspi id=%02X%02X%02X size=%lu KB\n", dfu_flash.jedec_id[0],
           dfu_flash.jedec_id[1], dfu_flash.jedec_id[2],
           (unsigned long)(dfu_flash.size / 1024U));
    printf("dfu: %s\n", dfu_flash_desc_str);

    dfu_addr = DFU_APP_ADDR;
    dfu_pending_reset = false;

    usbd_desc_register(busid, &dfu_descriptor);
    usbd_add_interface(busid, usbd_dfu_init_intf(busid, &dfu_intf));
    usbd_initialize(busid, reg_base, dfu_usb_event_handler);
    return 0;
}
