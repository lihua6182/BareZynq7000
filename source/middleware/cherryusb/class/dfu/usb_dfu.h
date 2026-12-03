/*
 * Copyright (c) 2022, sakumisu
 *
 * SPDX-License-Identifier: Apache-2.0
 */
#ifndef USB_DFU_H
#define USB_DFU_H

#include <stdint.h>

#define DFU_VERSION   0x0110U
#define DFUSE_VERSION 0x011AU

#define DFU_SUBCLASS_DFU     0x01U
#define DFU_PROTOCOL_RUNTIME 0x01U
#define DFU_PROTOCOL_DFU     0x02U

#define DFU_REQUEST_DETACH    0x00U
#define DFU_REQUEST_DNLOAD    0x01U
#define DFU_REQUEST_UPLOAD    0x02U
#define DFU_REQUEST_GETSTATUS 0x03U
#define DFU_REQUEST_CLRSTATUS 0x04U
#define DFU_REQUEST_GETSTATE  0x05U
#define DFU_REQUEST_ABORT     0x06U

#define DFU_FUNC_DESC 0x21U

#define DFU_ATTR_WILL_DETACH            0x08U
#define DFU_ATTR_MANIFESTATION_TOLERANT 0x04U
#define DFU_ATTR_CAN_UPLOAD             0x02U
#define DFU_ATTR_CAN_DNLOAD             0x01U

#define DFU_STATUS_OK               0x00U
#define DFU_STATUS_ERR_TARGET       0x01U
#define DFU_STATUS_ERR_FILE         0x02U
#define DFU_STATUS_ERR_WRITE        0x03U
#define DFU_STATUS_ERR_ERASE        0x04U
#define DFU_STATUS_ERR_CHECK_ERASED 0x05U
#define DFU_STATUS_ERR_PROG         0x06U
#define DFU_STATUS_ERR_VERIFY       0x07U
#define DFU_STATUS_ERR_ADDRESS      0x08U
#define DFU_STATUS_ERR_NOTDONE      0x09U
#define DFU_STATUS_ERR_FIRMWARE     0x0AU
#define DFU_STATUS_ERR_VENDOR       0x0BU
#define DFU_STATUS_ERR_USB          0x0CU
#define DFU_STATUS_ERR_POR          0x0DU
#define DFU_STATUS_ERR_UNKNOWN      0x0EU
#define DFU_STATUS_ERR_STALLEDPKT   0x0FU

#define DFU_STATE_APP_IDLE                0U
#define DFU_STATE_APP_DETACH              1U
#define DFU_STATE_DFU_IDLE                2U
#define DFU_STATE_DFU_DNLOAD_SYNC         3U
#define DFU_STATE_DFU_DNLOAD_BUSY         4U
#define DFU_STATE_DFU_DNLOAD_IDLE         5U
#define DFU_STATE_DFU_MANIFEST_SYNC       6U
#define DFU_STATE_DFU_MANIFEST            7U
#define DFU_STATE_DFU_MANIFEST_WAIT_RESET 8U
#define DFU_STATE_DFU_UPLOAD_IDLE         9U
#define DFU_STATE_DFU_ERROR               10U

#define DFU_SPECIAL_CMD_SET_ADDRESS_POINTER 0x21U
#define DFU_SPECIAL_CMD_ERASE               0x41U
#define DFU_SPECIAL_READ_UNPROTECT          0x92U

#define DFU_DESCRIPTOR_LEN 18U

#endif /* USB_DFU_H */
