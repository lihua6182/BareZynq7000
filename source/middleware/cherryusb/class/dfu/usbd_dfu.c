/*
 * Copyright (c) 2022 ~ 2026, sakumisu
 *
 * SPDX-License-Identifier: Apache-2.0
 */
#include "usbd_dfu.h"

#include "usbd_core.h"

struct usbd_dfu_priv {
    uint8_t dfu_state;
    uint8_t dfu_status;
};

static struct usbd_dfu_priv g_usbd_dfu[CONFIG_USBDEV_MAX_BUS];

static void dfu_fill_status(uint8_t* buf, uint8_t status, uint32_t poll_ms,
                            uint8_t state) {
    buf[0] = status;
    buf[1] = (uint8_t)(poll_ms & 0xFFU);
    buf[2] = (uint8_t)((poll_ms >> 8U) & 0xFFU);
    buf[3] = (uint8_t)((poll_ms >> 16U) & 0xFFU);
    buf[4] = state;
    buf[5] = 0U;
}

static int dfu_class_interface_request_handler(uint8_t busid,
                                               struct usb_setup_packet* setup,
                                               uint8_t** data, uint32_t* len) {
    struct usbd_dfu_priv* priv = &g_usbd_dfu[busid];

    switch (priv->dfu_state) {
        case DFU_STATE_APP_IDLE:
        case DFU_STATE_APP_DETACH:
            switch (setup->bRequest) {
                case DFU_REQUEST_DETACH:
                    *len = 0U;
                    break;
                case DFU_REQUEST_GETSTATUS:
                    dfu_fill_status(*data, priv->dfu_status, 0U,
                                    priv->dfu_state);
                    *len = 6U;
                    break;
                case DFU_REQUEST_GETSTATE:
                    (*data)[0] = priv->dfu_state;
                    *len = 1U;
                    break;
                default:
                    return -1;
            }
            break;

        case DFU_STATE_DFU_IDLE:
            switch (setup->bRequest) {
                case DFU_REQUEST_DNLOAD:
                    if (setup->wLength == 0U) {
                        usbd_dfu_end_load();
                        priv->dfu_state = DFU_STATE_DFU_MANIFEST_SYNC;
                    } else {
                        priv->dfu_status = DFU_STATUS_OK;
                        usbd_dfu_begin_load();
                        if (usbd_dfu_write(setup->wValue, *data,
                                           setup->wLength) < 0) {
                            if (priv->dfu_status == DFU_STATUS_OK) {
                                priv->dfu_status = DFU_STATUS_ERR_WRITE;
                            }
                            priv->dfu_state = DFU_STATE_DFU_ERROR;
                            /* Complete the status stage instead of stalling
                             * EP0: a stalled control endpoint leaves the
                             * whole device unaddressable until re-enumeration,
                             * while the host learns the real status from the
                             * following GETSTATUS. */
                        } else {
                            priv->dfu_state = DFU_STATE_DFU_DNLOAD_SYNC;
                        }
                    }
                    *len = 0U;
                    break;
                case DFU_REQUEST_UPLOAD: {
                    uint16_t actual_length = 0U;

                    priv->dfu_status = DFU_STATUS_OK;
                    usbd_dfu_begin_load();
                    if (usbd_dfu_read(setup->wValue, *data, setup->wLength,
                                      &actual_length) < 0) {
                        if (priv->dfu_status == DFU_STATUS_OK) {
                            priv->dfu_status = DFU_STATUS_ERR_ADDRESS;
                        }
                        priv->dfu_state = DFU_STATE_DFU_ERROR;
                        *len = 0U;
                        break;
                    }
                    if (actual_length < setup->wLength) {
                        usbd_dfu_end_load();
                        priv->dfu_state = DFU_STATE_DFU_IDLE;
                    } else {
                        priv->dfu_state = DFU_STATE_DFU_UPLOAD_IDLE;
                    }
                    *len = actual_length;
                    break;
                }
                case DFU_REQUEST_ABORT:
                    priv->dfu_status = DFU_STATUS_OK;
                    priv->dfu_state = DFU_STATE_DFU_IDLE;
                    *len = 0U;
                    break;
                case DFU_REQUEST_GETSTATUS:
                    dfu_fill_status(*data, priv->dfu_status, 0U,
                                    priv->dfu_state);
                    *len = 6U;
                    break;
                case DFU_REQUEST_GETSTATE:
                    (*data)[0] = priv->dfu_state;
                    *len = 1U;
                    break;
                default:
                    return -1;
            }
            break;

        case DFU_STATE_DFU_DNLOAD_SYNC:
            switch (setup->bRequest) {
                case DFU_REQUEST_GETSTATUS:
                    priv->dfu_state = DFU_STATE_DFU_DNLOAD_BUSY;
                    dfu_fill_status(*data, priv->dfu_status, 1U,
                                    priv->dfu_state);
                    *len = 6U;
                    break;
                case DFU_REQUEST_GETSTATE:
                    (*data)[0] = priv->dfu_state;
                    *len = 1U;
                    break;
                case DFU_REQUEST_ABORT:
                    priv->dfu_status = DFU_STATUS_OK;
                    priv->dfu_state = DFU_STATE_DFU_IDLE;
                    *len = 0U;
                    break;
                default:
                    return -1;
            }
            break;

        case DFU_STATE_DFU_DNLOAD_BUSY:
            switch (setup->bRequest) {
                case DFU_REQUEST_GETSTATUS:
                    priv->dfu_state = DFU_STATE_DFU_DNLOAD_IDLE;
                    dfu_fill_status(*data, priv->dfu_status, 0U,
                                    priv->dfu_state);
                    *len = 6U;
                    break;
                case DFU_REQUEST_GETSTATE:
                    (*data)[0] = priv->dfu_state;
                    *len = 1U;
                    break;
                default:
                    return -1;
            }
            break;

        case DFU_STATE_DFU_DNLOAD_IDLE:
            switch (setup->bRequest) {
                case DFU_REQUEST_DNLOAD:
                    if (setup->wLength == 0U) {
                        usbd_dfu_end_load();
                        priv->dfu_state = DFU_STATE_DFU_MANIFEST_SYNC;
                    } else {
                        priv->dfu_status = DFU_STATUS_OK;
                        if (usbd_dfu_write(setup->wValue, *data,
                                           setup->wLength) < 0) {
                            if (priv->dfu_status == DFU_STATUS_OK) {
                                priv->dfu_status = DFU_STATUS_ERR_WRITE;
                            }
                            priv->dfu_state = DFU_STATE_DFU_ERROR;
                        } else {
                            priv->dfu_state = DFU_STATE_DFU_DNLOAD_SYNC;
                        }
                    }
                    *len = 0U;
                    break;
                case DFU_REQUEST_ABORT:
                    priv->dfu_status = DFU_STATUS_OK;
                    priv->dfu_state = DFU_STATE_DFU_IDLE;
                    *len = 0U;
                    break;
                case DFU_REQUEST_GETSTATUS:
                    dfu_fill_status(*data, priv->dfu_status, 0U,
                                    priv->dfu_state);
                    *len = 6U;
                    break;
                case DFU_REQUEST_GETSTATE:
                    (*data)[0] = priv->dfu_state;
                    *len = 1U;
                    break;
                default:
                    return -1;
            }
            break;

        case DFU_STATE_DFU_UPLOAD_IDLE:
            switch (setup->bRequest) {
                case DFU_REQUEST_UPLOAD: {
                    uint16_t actual_length = 0U;

                    if (usbd_dfu_read(setup->wValue, *data, setup->wLength,
                                      &actual_length) < 0) {
                        if (priv->dfu_status == DFU_STATUS_OK) {
                            priv->dfu_status = DFU_STATUS_ERR_ADDRESS;
                        }
                        priv->dfu_state = DFU_STATE_DFU_ERROR;
                        *len = 0U;
                        break;
                    }
                    if (actual_length < setup->wLength) {
                        usbd_dfu_end_load();
                        priv->dfu_state = DFU_STATE_DFU_IDLE;
                    } else {
                        priv->dfu_state = DFU_STATE_DFU_UPLOAD_IDLE;
                    }
                    *len = actual_length;
                    break;
                }
                case DFU_REQUEST_ABORT:
                    priv->dfu_status = DFU_STATUS_OK;
                    priv->dfu_state = DFU_STATE_DFU_IDLE;
                    *len = 0U;
                    break;
                case DFU_REQUEST_GETSTATUS:
                    dfu_fill_status(*data, priv->dfu_status, 0U,
                                    priv->dfu_state);
                    *len = 6U;
                    break;
                case DFU_REQUEST_GETSTATE:
                    (*data)[0] = priv->dfu_state;
                    *len = 1U;
                    break;
                default:
                    return -1;
            }
            break;

        case DFU_STATE_DFU_MANIFEST_SYNC:
            switch (setup->bRequest) {
                case DFU_REQUEST_GETSTATUS:
                    priv->dfu_state = DFU_STATE_DFU_MANIFEST;
                    dfu_fill_status(*data, DFU_STATUS_OK, 0U, priv->dfu_state);
                    *len = 6U;
                    usbd_dfu_reset();
                    break;
                case DFU_REQUEST_GETSTATE:
                    (*data)[0] = priv->dfu_state;
                    *len = 1U;
                    break;
                default:
                    return -1;
            }
            break;

        case DFU_STATE_DFU_MANIFEST:
        case DFU_STATE_DFU_MANIFEST_WAIT_RESET:
            switch (setup->bRequest) {
                case DFU_REQUEST_GETSTATUS:
                    priv->dfu_state = DFU_STATE_DFU_MANIFEST_WAIT_RESET;
                    dfu_fill_status(*data, DFU_STATUS_OK, 0U, priv->dfu_state);
                    *len = 6U;
                    usbd_dfu_reset();
                    break;
                case DFU_REQUEST_GETSTATE:
                    (*data)[0] = priv->dfu_state;
                    *len = 1U;
                    break;
                default:
                    return -1;
            }
            break;

        case DFU_STATE_DFU_ERROR:
            switch (setup->bRequest) {
                case DFU_REQUEST_CLRSTATUS:
                case DFU_REQUEST_ABORT:
                    priv->dfu_status = DFU_STATUS_OK;
                    priv->dfu_state = DFU_STATE_DFU_IDLE;
                    *len = 0U;
                    break;
                case DFU_REQUEST_GETSTATUS:
                    dfu_fill_status(*data, priv->dfu_status, 0U,
                                    priv->dfu_state);
                    *len = 6U;
                    break;
                case DFU_REQUEST_GETSTATE:
                    (*data)[0] = priv->dfu_state;
                    *len = 1U;
                    break;
                default:
                    return -1;
            }
            break;

        default:
            return -1;
    }

    return 0;
}

static void dfu_notify_handler(uint8_t busid, uint8_t event, void* arg) {
    (void)arg;

    switch (event) {
        case USBD_EVENT_RESET:
        case USBD_EVENT_CONFIGURED:
            g_usbd_dfu[busid].dfu_state = DFU_STATE_DFU_IDLE;
            g_usbd_dfu[busid].dfu_status = DFU_STATUS_OK;
            break;
        default:
            break;
    }
}

struct usbd_interface* usbd_dfu_init_intf(uint8_t busid,
                                          struct usbd_interface* intf) {
    g_usbd_dfu[busid].dfu_state = DFU_STATE_DFU_IDLE;
    g_usbd_dfu[busid].dfu_status = DFU_STATUS_OK;

    intf->class_interface_handler = dfu_class_interface_request_handler;
    intf->class_endpoint_handler = NULL;
    intf->vendor_handler = NULL;
    intf->notify_handler = dfu_notify_handler;

    return intf;
}

uint8_t usbd_dfu_get_state(uint8_t busid) {
    return g_usbd_dfu[busid].dfu_state;
}

void usbd_dfu_set_status(uint8_t busid, uint8_t status) {
    g_usbd_dfu[busid].dfu_status = status;
}

__WEAK void usbd_dfu_begin_load(void) {}

__WEAK void usbd_dfu_end_load(void) {}

__WEAK void usbd_dfu_reset(void) {}

__WEAK int usbd_dfu_write(uint16_t value, const uint8_t* data,
                          uint16_t length) {
    (void)value;
    (void)data;
    (void)length;
    return 0;
}

__WEAK int usbd_dfu_read(uint16_t value, uint8_t* data, uint16_t length,
                         uint16_t* actual_length) {
    (void)value;
    (void)data;
    (void)length;
    *actual_length = 0U;
    return 0;
}
