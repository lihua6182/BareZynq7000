#include "zynq_cache.h"

#include "zynq_soc.h"

#define CACHE_LINE_BYTES (32U)

static uint32_t cache_line_first(uintptr_t addr) {
    return (uint32_t)addr & ~(CACHE_LINE_BYTES - 1U);
}

static uint32_t cache_line_end(uintptr_t addr, size_t size) {
    return (uint32_t)((addr + size + CACHE_LINE_BYTES - 1U) &
                      ~(CACHE_LINE_BYTES - 1U));
}

static void cache_l1_clean_mva(void* va) {
    asm volatile("mcr p15, 0, %0, c7, c10, 1" : : "r"(va) : "memory");
    dmb();
}

static void cache_l1_invalidate_mva(void* va) {
    asm volatile("mcr p15, 0, %0, c7, c6, 1" : : "r"(va) : "memory");
    dmb();
}

static void cache_l1_lines(uintptr_t addr, uint32_t end, void (*op)(void*)) {
    uint32_t p = cache_line_first(addr);

    for (; p < end; p += CACHE_LINE_BYTES) {
        op((void*)(uintptr_t)p);
    }
    dsb();
}

static void cache_l2_lines(uintptr_t addr, uint32_t end,
                           volatile uint32_t* reg) {
    uint32_t p = cache_line_first(addr);

    for (; p < end; p += CACHE_LINE_BYTES) {
        *reg = p;
    }
    l2c->cache_sync = 0U;
    dsb();
}

void cache_clean(const void* addr, size_t size) {
    if (size != 0U) {
        uint32_t end = cache_line_end((uintptr_t)addr, size);

        cache_l1_lines((uintptr_t)addr, end, cache_l1_clean_mva);
        cache_l2_lines((uintptr_t)addr, end, &l2c->clean_line_pa);
    }
}

void cache_invalidate(const void* addr, size_t size) {
    if (size != 0U) {
        uint32_t end = cache_line_end((uintptr_t)addr, size);

        cache_l1_lines((uintptr_t)addr, end, cache_l1_invalidate_mva);
        cache_l2_lines((uintptr_t)addr, end, &l2c->inv_line_pa);
    }
}

void cache_clean_acp(const void* addr, size_t size) {
    if (size != 0U) {
        uint32_t end = cache_line_end((uintptr_t)addr, size);

        cache_l1_lines((uintptr_t)addr, end, cache_l1_clean_mva);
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
    way_shift = (ways > 1U) ? (32U - (uint32_t)__builtin_clz(ways - 1U)) : 0U;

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
