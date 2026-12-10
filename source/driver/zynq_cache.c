#include "zynq_cache.h"

#include "zynq_soc.h"

#define CACHE_LINE_BYTES (32U)

static uint32_t cache_line_first(uintptr_t addr) {
    return (uint32_t)addr & ~(CACHE_LINE_BYTES - 1U);
}

static uintptr_t cache_address(uintptr_t va) {
    uint32_t section = va >> 20;
    if (section == 0xFB0U || section == (OCM_NC_ALIAS_BASE >> 20)) {
        return va & 0xFFFFFU;
    }
    return va;
}

static void cache_l1_clean_mva(void* va) {
    asm volatile("mcr p15, 0, %0, c7, c10, 1" : : "r"(va) : "memory");
    dmb();
}

static void cache_l1_invalidate_mva(void* va) {
    asm volatile("mcr p15, 0, %0, c7, c6, 1" : : "r"(va) : "memory");
    dmb();
}

static void cache_l1_lines(uintptr_t first, uintptr_t last, void (*op)(void*)) {
    for (uintptr_t line = first;; line += CACHE_LINE_BYTES) {
        op((void*)cache_address(line));
        if (line == last) {
            break;
        }
    }
    dsb();
}

static void cache_l2_lines(uintptr_t first, uintptr_t last,
                           volatile uint32_t* reg) {
    for (uintptr_t line = first;; line += CACHE_LINE_BYTES) {
        *reg = cache_address(line);
        if (line == last) {
            break;
        }
    }
    l2c->cache_sync = 0U;
    dsb();
}

static bool cache_range_valid(uintptr_t addr, size_t size) {
    return size != 0U && size - 1U <= UINTPTR_MAX - addr;
}

void cache_clean(const void* addr, size_t size) {
    uintptr_t start = (uintptr_t)addr;
    if (cache_range_valid(start, size)) {
        uintptr_t first = cache_line_first(start);
        uintptr_t last = cache_line_first(start + (size - 1U));
        cache_l1_lines(first, last, cache_l1_clean_mva);
        cache_l2_lines(first, last, &l2c->clean_line_pa);
    }
}

void cache_invalidate(const void* addr, size_t size) {
    uintptr_t start = (uintptr_t)addr;
    if (!cache_range_valid(start, size)) {
        return;
    }
    uintptr_t end = start + (size - 1U);
    uintptr_t first = cache_line_first(start);
    uintptr_t last = cache_line_first(end);

    if (start != first) {
        cache_clean((const void*)first, CACHE_LINE_BYTES);
    }
    if ((end - last != CACHE_LINE_BYTES - 1U) &&
        (last != first || start == first)) {
        cache_clean((const void*)last, CACHE_LINE_BYTES);
    }
    cache_l2_lines(first, last, &l2c->inv_line_pa);
    cache_l1_lines(first, last, cache_l1_invalidate_mva);
}

void cache_clean_acp(const void* addr, size_t size) {
    uintptr_t start = (uintptr_t)addr;
    if (cache_range_valid(start, size)) {
        cache_l1_lines(cache_line_first(start),
                       cache_line_first(start + (size - 1U)),
                       cache_l1_clean_mva);
    }
}

void cache_clean_inv_all(void) {
    uint32_t ccsidr;
    uint32_t line_shift;
    uint32_t ways;
    uint32_t sets;
    uint32_t way_shift;
    uint32_t way;
    uint32_t set;
    uint32_t l2_ways;
    uint32_t mask;

    asm volatile("mcr p15, 2, %0, c0, c0, 0" : : "r"(0U) : "memory");
    isb();
    asm volatile("mrc p15, 1, %0, c0, c0, 0" : "=r"(ccsidr));

    line_shift = (ccsidr & 7U) + 4U;
    ways = ((ccsidr >> 3U) & 0x3FFU) + 1U;
    sets = ((ccsidr >> 13U) & 0x7FFFU) + 1U;
    way_shift = (ways > 1U) ? (uint32_t)__builtin_clz(ways - 1U) : 0U;

    for (way = 0U; way < ways; way++) {
        for (set = 0U; set < sets; set++) {
            uint32_t val = (way << way_shift) | (set << line_shift);

            asm volatile("mcr p15, 0, %0, c7, c14, 2" : : "r"(val) : "memory");
        }
    }
    dsb();

    if ((l2c->control & 1U) != 0U) {
        l2_ways = ((l2c->aux_cnt & (1U << 16U)) != 0U) ? 16U : 8U;
        mask = (1U << l2_ways) - 1U;

        l2c->clean_inv_way = mask;
        while ((l2c->clean_inv_way & mask) != 0U) {
        }
        l2c->cache_sync = 0U;
        dsb();
    }
}

void cache_invalidate_icache_all(void) {
    asm volatile("mcr p15, 0, %0, c7, c5, 0" : : "r"(0U) : "memory");
    asm volatile("mcr p15, 0, %0, c7, c5, 6" : : "r"(0U) : "memory");
    dsb();
    isb();
}
