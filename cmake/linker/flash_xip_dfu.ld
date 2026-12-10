ENTRY(reset_handler)

NOCROSSREFS_TO(.text .fast)
NOCROSSREFS_TO(.rodata .fast)

__dfu_app_offset__  = 0x20000;
__dfu_header_size__ = 0x20;

MEMORY
{
    RAM          (rwx) : ORIGIN = 0x00000000, LENGTH = 192K
    NO_CACHE_RAM (rwx) : ORIGIN = 0xFFFF0000, LENGTH = 64K
    FLASH        (rx)  : ORIGIN = 0xFC000000 + __dfu_app_offset__,
                         LENGTH = 4M - __dfu_app_offset__
}

__ram_end__ = ORIGIN(RAM) + LENGTH(RAM);

SECTIONS
{
    .dfu_header ORIGIN(FLASH) :
    {
        KEEP(*(.dfu_header))
    } > FLASH

    .vectors ORIGIN(FLASH) + __dfu_header_size__ :
    {
        KEEP(*(.vectors))
    } > FLASH

    .text : ALIGN(4)
    {
        KEEP(*(.init .init.*))
        *(.text .text.*)
        . = ALIGN(4);
    } > FLASH

    .rodata : ALIGN(4)
    {
        *(.rodata .rodata.*)
        . = ALIGN(4);
    } > FLASH

    .init_array : ALIGN(4)
    {
        __preinit_array_start = .;
        KEEP(*(.preinit_array))
        __preinit_array_end = .;

        __init_array_start = .;
        KEEP(*(SORT_BY_INIT_PRIORITY(.init_array.*)))
        KEEP(*(.init_array))
        __init_array_end = .;
        . = ALIGN(4);
    } > FLASH

    .null_reserve (NOLOAD) :
    {
        . += 32;
    } > RAM

    .fast : ALIGN(4)
    {
        __fast_start__ = .;
        *(.fast .fast.*)
        . = ALIGN(4);
        __fast_end__ = .;
    } > RAM AT > FLASH
    __fast_load__ = LOADADDR(.fast);

    .data : ALIGN(4)
    {
        __data_start__ = .;
        *(.data .data.*)
        . = ALIGN(4);
        __data_end__ = .;
    } > RAM AT > FLASH
    __data_load__ = LOADADDR(.data);

    .rtt (NOLOAD) : ALIGN(32)
    {
        KEEP(*(.rtt))
    } > RAM

    .bss (NOLOAD) : ALIGN(4)
    {
        __bss_start__ = .;
        *(.bss .bss.*)
        *(COMMON)
        . = ALIGN(4);
        __bss_end__ = .;
    } > RAM

    __irq_stack_size__ = 4K;
    __und_stack_size__ = 256;
    __abt_stack_size__ = 256;
    __fiq_stack_size__ = 256;
    __svc_stack_size__ = 512;
    __sys_stack_size__ = 8K;

    __stack_irq_end__   = __ram_end__;
    __stack_und_end__   = __stack_irq_end__ - __irq_stack_size__;
    __stack_abt_end__   = __stack_und_end__ - __und_stack_size__;
    __stack_fiq_end__   = __stack_abt_end__ - __abt_stack_size__;
    __stack_svc_end__   = __stack_fiq_end__ - __fiq_stack_size__;
    __stack_sys_end__   = __stack_svc_end__ - __svc_stack_size__;
    __stack_sys_start__ = __stack_sys_end__ - __sys_stack_size__;

    __heap_start__ = ALIGN(__bss_end__, 8);
    __heap_end__   = __stack_sys_start__;

    .mmu_table (NOLOAD) : ALIGN(16K)
    {
        KEEP(*(.mmu_table))
    } > NO_CACHE_RAM

    .no_cache_ram (NOLOAD) : ALIGN(16)
    {
        __no_cache_ram_start__ = .;
        KEEP(*(.no_cache_ram .no_cache_ram.*))
        . = ALIGN(4);
        __no_cache_ram_end__ = .;
    } > NO_CACHE_RAM

    ASSERT(SIZEOF(.dfu_header) == __dfu_header_size__,
           ".dfu_header must be 32 bytes so .vectors stays 32-byte aligned")
    ASSERT(ADDR(.vectors) % 32 == 0,
           ".vectors must be 32-byte aligned")
    ASSERT(SIZEOF(.vectors) == 32,
           ".vectors must contain exactly eight 32-bit exception slots")

    ASSERT(ADDR(.fast) >= ADDR(.null_reserve) + SIZEOF(.null_reserve),
           ".fast must not overlap the NULL guard")
    ASSERT(__heap_start__ + 48K <= __heap_end__,
           "OCM overflow: boot LZMA requires 48 KiB of heap below the stacks")
    ASSERT(ORIGIN(NO_CACHE_RAM) == 0xFFFC0000 + __ram_end__,
           "NO_CACHE_RAM must alias the 64 KiB OCM block right above RAM")

    ASSERT(ADDR(.rtt) + SIZEOF(.rtt) <= 0x100000,
           "RTT block must stay inside the 0xFB100000 non-cacheable alias")

    /DISCARD/ :
    {
        *(.boot_header)
        *(.comment)
        *(.ARM.extab* .ARM.exidx* .gnu.linkonce.armextab.* .gnu.linkonce.armexidx.*)
    }
}
