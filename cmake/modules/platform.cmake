include_guard(GLOBAL)

add_library(platform INTERFACE)

set(arm_abi_options
    -mcpu=cortex-a9
    -marm
    -mfloat-abi=hard
    -mfpu=neon
)

target_compile_options(platform
    INTERFACE
    ${arm_abi_options}
    -ffunction-sections
    -fdata-sections
    -fstack-usage
    -mno-unaligned-access
    -fno-builtin
    "$<$<COMPILE_LANGUAGE:C>:-Wall;-Wextra;-Wshadow;-Wpedantic;-Wdouble-promotion;-Wno-unused-parameter;-Wno-unused-function>"
    "$<$<COMPILE_LANGUAGE:ASM>:-x>"
    "$<$<COMPILE_LANGUAGE:ASM>:assembler-with-cpp>"
)

target_compile_features(platform
    INTERFACE
    c_std_23
)

target_link_options(platform
    INTERFACE
    ${arm_abi_options}
    --specs=nano.specs
    -nostartfiles
    -Wl,--gc-sections
    -Wl,--print-memory-usage
    -Wl,--no-warn-rwx-segments
)
