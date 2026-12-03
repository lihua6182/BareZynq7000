#include "board_rtt.h"

#include <stdbool.h>
#include <string.h>

#include "zynq_common.h"
#include "zynq_soc.h"

#define RTT_UP_SIZE   (4096U) /* power of two */
#define RTT_DOWN_SIZE (64U)   /* power of two */

/* Probe-shared indices: CPU access must bypass the cache (soc_ocm_nc_alias). */
#define RTT_NOCACHE __attribute__((section(".rtt")))

struct rtt_buffer {
    const char* name;
    char* data;
    uint32_t size;
    volatile uint32_t write;
    volatile uint32_t read;
    uint32_t flags; /* 0: skip when full */
};

struct rtt_control {
    char id[16];
    uint32_t up_count;
    uint32_t down_count;
    struct rtt_buffer up[1];
    struct rtt_buffer down[1];
};

/* Outside .bss: startup must not touch it through the cached VMA. */
static RTT_NOCACHE struct rtt_control _SEGGER_RTT;
static RTT_NOCACHE char rtt_up_data[RTT_UP_SIZE];
static RTT_NOCACHE char rtt_down_data[RTT_DOWN_SIZE];

static bool rtt_initialized;
static volatile bool rtt_up_busy;

void board_rtt_init(void) {
    struct rtt_control* ctrl = soc_ocm_nc_alias(&_SEGGER_RTT);

    if (rtt_initialized) {
        return;
    }
    rtt_initialized = true;

    memset(ctrl, 0, sizeof(*ctrl));
    memcpy(ctrl->id, "SEGGER RTT", sizeof("SEGGER RTT"));
    ctrl->up_count = 1U;
    ctrl->down_count = 1U;

    /* Host-visible addresses: the VMA, not the alias. */
    ctrl->up[0].name = "Terminal";
    ctrl->up[0].data = rtt_up_data;
    ctrl->up[0].size = RTT_UP_SIZE;

    ctrl->down[0].name = "Terminal";
    ctrl->down[0].data = rtt_down_data;
    ctrl->down[0].size = RTT_DOWN_SIZE;

    dmb();
}

void board_rtt_write(const char* data, size_t len) {
    struct rtt_buffer* up;
    const uint32_t mask = RTT_UP_SIZE - 1U;

    board_rtt_init();

    /* printf also runs from IRQs; a nested writer would corrupt the ring. */
    if (rtt_up_busy) {
        return;
    }
    rtt_up_busy = true;

    up = soc_ocm_nc_alias(&_SEGGER_RTT.up[0]);

    while (len > 0) {
        uint32_t write = up->write;
        uint32_t space = (up->read - write - 1U) & mask;
        uint32_t chunk;

        if (space == 0) {
            break;
        }

        chunk = ((uint32_t)len < space) ? (uint32_t)len : space;
        if (chunk > up->size - write) {
            chunk = up->size - write;
        }

        memcpy((char*)soc_ocm_nc_alias(up->data) + write, data, chunk);
        dmb();
        up->write = (write + chunk) & mask;

        data += chunk;
        len -= chunk;
    }

    rtt_up_busy = false;
}

size_t board_rtt_read(char* data, size_t len) {
    struct rtt_buffer* down;
    const uint32_t mask = RTT_DOWN_SIZE - 1U;
    uint32_t write;
    uint32_t read;
    uint32_t chunk;

    board_rtt_init();
    down = soc_ocm_nc_alias(&_SEGGER_RTT.down[0]);

    write = down->write;
    read = down->read;
    chunk = (write - read) & mask;

    if (chunk > (uint32_t)len) {
        chunk = (uint32_t)len;
    }
    if (chunk > down->size - read) {
        chunk = down->size - read;
    }
    if (chunk == 0U) {
        return 0U;
    }

    memcpy(data, (const char*)soc_ocm_nc_alias(down->data) + read, chunk);
    dmb();
    down->read = (read + chunk) & mask;

    return chunk;
}
