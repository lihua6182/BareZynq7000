#include <stdio.h>

#include "board.h"
#include "zynq_clock.h"
#include "zynq_soc.h"
#include "zynq_cache.h"
#include "zynq_tick.h"

#define BENCH_BYTES (64U * 1024U)

static uint32_t bench_buf[BENCH_BYTES / 4U] __attribute__((aligned(64)));
static volatile uint32_t bench_sink;
static volatile uint64_t bench_sink64;

static uint32_t gt_hz;
static uint32_t cpu_hz;

static uint64_t gt_ticks(void) {
    uint32_t hi = mpcore->gt_counter_hi;
    uint32_t lo = mpcore->gt_counter_lo;

    if (mpcore->gt_counter_hi != hi) {
        hi = mpcore->gt_counter_hi;
        lo = mpcore->gt_counter_lo;
    }
    return ((uint64_t)hi << 32) | lo;
}

static __attribute__((noinline)) uint32_t
bench_read(volatile const uint32_t* p, uint32_t words) {
    uint32_t acc = 0U;
    uint32_t i = 0U;

    for (; (i + 4U) <= words; i += 4U) {
        acc += p[i];
        acc += p[i + 1U];
        acc += p[i + 2U];
        acc += p[i + 3U];
    }
    for (; i < words; i++) {
        acc += p[i];
    }
    return acc;
}

static __attribute__((noinline)) void bench_write(volatile uint32_t* p,
                                                  uint32_t words,
                                                  uint32_t seed) {
    uint32_t i = 0U;

    for (; (i + 4U) <= words; i += 4U) {
        p[i] = seed + i;
        p[i + 1U] = seed + i;
        p[i + 2U] = seed + i;
        p[i + 3U] = seed + i;
    }
    for (; i < words; i++) {
        p[i] = seed + i;
    }
}

static __attribute__((noinline)) void bench_copy(volatile uint32_t* dst,
                                                 volatile const uint32_t* src,
                                                 uint32_t words) {
    uint32_t i = 0U;

    for (; (i + 4U) <= words; i += 4U) {
        dst[i] = src[i];
        dst[i + 1U] = src[i + 1U];
        dst[i + 2U] = src[i + 2U];
        dst[i + 3U] = src[i + 3U];
    }
    for (; i < words; i++) {
        dst[i] = src[i];
    }
}

static __attribute__((noinline)) uint64_t
bench_read64(volatile const uint64_t* p, uint32_t dwords) {
    uint64_t acc = 0U;
    uint32_t i;

    for (i = 0U; i < dwords; i++) {
        acc += p[i];
    }
    return acc;
}

static __attribute__((noinline)) void bench_write64(volatile uint64_t* p,
                                                    uint32_t dwords,
                                                    uint64_t seed) {
    uint32_t i;

    for (i = 0U; i < dwords; i++) {
        p[i] = seed + i;
    }
}

static __attribute__((noinline)) void bench_copy64(volatile uint64_t* dst,
                                                   volatile const uint64_t* src,
                                                   uint32_t dwords) {
    uint32_t i;

    for (i = 0U; i < dwords; i++) {
        dst[i] = src[i];
    }
}

static void report(const char* mode, const char* op, uint32_t bytes,
                   uint32_t word_bytes, uint64_t ticks) {
    uint64_t bytes_per_s = ((uint64_t)bytes * (uint64_t)gt_hz) / ticks;
    uint32_t mbps_x10 = (uint32_t)(bytes_per_s / 100000U);
    uint64_t cpu_ticks = (ticks * (uint64_t)cpu_hz) / (uint64_t)gt_hz;
    uint32_t cpw_x100 = (uint32_t)((cpu_ticks * (uint64_t)word_bytes *
                                    (uint64_t)100U) /
                                   (uint64_t)bytes);

    printf("  %-8s %-9s %6lu B  %5lu.%lu MB/s  %3lu.%02lu cyc/%luB\n", mode,
           op, (unsigned long)bytes, (unsigned long)(mbps_x10 / 10U),
           (unsigned long)(mbps_x10 % 10U), (unsigned long)(cpw_x100 / 100U),
           (unsigned long)(cpw_x100 % 100U), (unsigned long)word_bytes);
}

static void run_case(const char* mode, volatile uint32_t* p, uint32_t bytes) {
    uint32_t words = bytes / 4U;
    uint64_t t0;
    uint64_t t1;

    /* dsb() drains the store buffer so uncached writes are timed. */
    (void)bench_read(p, words);
    dsb();
    t0 = gt_ticks();
    bench_sink += bench_read(p, words);
    dsb();
    t1 = gt_ticks();
    report(mode, "read", bytes, 4U, t1 - t0);

    bench_write(p, words, 0x1000U);
    dsb();
    t0 = gt_ticks();
    bench_write(p, words, 0x2000U);
    dsb();
    t1 = gt_ticks();
    report(mode, "write", bytes, 4U, t1 - t0);

    bench_copy(p + words / 2U, p, words / 2U);
    dsb();
    t0 = gt_ticks();
    bench_copy(p + words / 2U, p, words / 2U);
    dsb();
    t1 = gt_ticks();
    report(mode, "copy", bytes / 2U, 4U, t1 - t0);
}

static void run_case64(const char* mode, volatile uint64_t* p, uint32_t bytes) {
    uint32_t dwords = bytes / 8U;
    uint64_t t0;
    uint64_t t1;

    (void)bench_read64(p, dwords);
    dsb();
    t0 = gt_ticks();
    bench_sink64 += bench_read64(p, dwords);
    dsb();
    t1 = gt_ticks();
    report(mode, "read64", bytes, 8U, t1 - t0);

    bench_write64(p, dwords, 0x1000U);
    dsb();
    t0 = gt_ticks();
    bench_write64(p, dwords, 0x2000U);
    dsb();
    t1 = gt_ticks();
    report(mode, "write64", bytes, 8U, t1 - t0);

    bench_copy64(p + dwords / 2U, p, dwords / 2U);
    dsb();
    t0 = gt_ticks();
    bench_copy64(p + dwords / 2U, p, dwords / 2U);
    dsb();
    t1 = gt_ticks();
    report(mode, "copy64", bytes / 2U, 8U, t1 - t0);
}

int main(void) {
    struct clock_freqs clocks;
    volatile uint32_t* cached = bench_buf;
    volatile uint32_t* uncached = soc_ocm_nc_alias(bench_buf);
    uint32_t t_ms;
    uint64_t t0;
    uint64_t t1;

    board_init();

    clock_freqs_get(&clocks);
    cpu_hz = clocks.cpu;

    mpcore->gt_control = 1U;
    dsb();
    t0 = gt_ticks();
    t_ms = tick_get();
    while ((tick_get() - t_ms) < 1000U) {
    }
    t1 = gt_ticks();
    gt_hz = (uint32_t)(t1 - t0);

    printf("ocm bench: cpu %lu.%03lu MHz, gt %lu.%03lu MHz\n",
           (unsigned long)(cpu_hz / 1000000U),
           (unsigned long)((cpu_hz / 1000U) % 1000U),
           (unsigned long)(gt_hz / 1000000U),
           (unsigned long)((gt_hz / 1000U) % 1000U));

    run_case("cached", cached, 4U * 1024U);
    run_case("uncached", uncached, 4U * 1024U);
    run_case("cached", cached, 32U * 1024U);
    run_case("uncached", uncached, 32U * 1024U);
    run_case("cached", cached, 64U * 1024U);
    run_case("uncached", uncached, 64U * 1024U);

    run_case64("cached", (volatile uint64_t*)bench_buf, 64U * 1024U);
    run_case64("uncached", soc_ocm_nc_alias(bench_buf), 64U * 1024U);

    cache_invalidate(bench_buf, 64U * 1024U);
    dsb();
    t0 = gt_ticks();
    bench_sink += bench_read(cached, 64U * 1024U / 4U);
    dsb();
    t1 = gt_ticks();
    report("cold", "read", 64U * 1024U, 4U, t1 - t0);

    printf("sink %lu %lu\n", (unsigned long)bench_sink,
           (unsigned long)(bench_sink64 & 0xFFFFFFFFU));
    for (;;) {
        tick_mdelay(1000U);
    }
}
