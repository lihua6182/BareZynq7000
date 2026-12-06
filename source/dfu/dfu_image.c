#include "dfu_image.h"

const struct dfu_app_header dfu_app_header
    __attribute__((section(".dfu_header"), used)) = {
        .magic = DFU_APP_MAGIC,
};
