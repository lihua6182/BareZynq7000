#include "board.h"

#include <stdio.h>

#include "board_rtt.h"
#include "zynq_clock.h"
#include "zynq_irq.h"
#include "zynq_mio.h"
#include "zynq_tick.h"
#include "regs/devcfg.h"
#include "regs/qspi.h"
#if BOARD_PL_ENABLE
#include "generated/board_pl_bitstream.h"
#endif

int _write(int file, char* ptr, int len) {
    (void)file;

    board_rtt_write(ptr, (size_t)len);
    return len;
}

int _read(int file, char* ptr, int len) {
    int got = 0;

    (void)file;

    while (got < len) {
        got += (int)board_rtt_read(&ptr[got], (size_t)(len - got));
    }
    return got;
}

void board_led_init(void) {
    mio_enable_clock();
    mio_set_function(BOARD_LED_MIO, MIO_FN_GPIO);
    mio_direction_output(BOARD_LED_MIO, 0);
}

void board_led_toggle(void) { mio_toggle(BOARD_LED_MIO); }

static void board_print_mhz(const char* name, uint32_t hz) {
    printf("clk %-12s: %lu.%03lu MHz\n", name, (unsigned long)(hz / 1000000U),
           (unsigned long)((hz / 1000U) % 1000U));
}

static void board_print_banner(void) {
    const char* banner =
        "011111111111\n"
        "011111111111\n"
        "       1111  111      111  111  1110       1110 111\n"
        "     1111     111    111   1111101111    1111011111\n"
        "   11110       111  0110   111    1110  111     111\n"
        "  1111         0110 111    111    1110  111     111\n"
        "1111            111111     111    1110  1110    111\n"
        "1111111111110    1111      111    1110   1111111111\n"
        "                 1110                           111\n"
        "              111111                            111\n";

    printf("\n\n");
    printf("%s\n", banner);
}

static void board_print_clocks(void) {
    struct clock_freqs clocks;
    uint32_t presc;

    clock_freqs_get(&clocks);
    presc = (qspi->cr & QSPI_CR_PRESC_Msk) >> QSPI_CR_PRESC_Pos;

    board_print_mhz("arm_pll", clocks.arm_pll);
    board_print_mhz("io_pll", clocks.io_pll);
    board_print_mhz("cpu", clocks.cpu);
    board_print_mhz("cpu_1x", clocks.cpu_1x);
    board_print_mhz("qspi_sck", clocks.qspi_ref / (2U << presc));
}

#if BOARD_PL_ENABLE
static void board_pl_init(void) {
    enum pl_status status;
    uint32_t t0;

    printf("pl loading...\n");
    t0 = tick_get();
    status = pl_load(pl_img, PL_IMG_LEN);
    printf("pl %s: %u, %lu ms, mctrl=%08lX status=%08lX int_sts=%08lX\n",
           (status == PL_OK) ? "ok" : "load failed", (unsigned)status,
           (unsigned long)(tick_get() - t0), (unsigned long)devcfg->mctrl,
           (unsigned long)devcfg->status, (unsigned long)devcfg->int_sts);
    if (status != PL_OK) {
        return;
    }

    clock_fclk_config(fclk0, fclk_src_io, 10U, 1U, true);
    clock_fclk_config(fclk1, fclk_src_io, 20U, 1U, true);
    pl_reset_release_all();
}
#endif

void board_init(void) {
    irq_enable_global();
    tick_start();

    board_rtt_init();
    board_print_banner();
    board_print_clocks();
    board_led_init();
#if BOARD_PL_ENABLE
    board_pl_init();
#endif
}
