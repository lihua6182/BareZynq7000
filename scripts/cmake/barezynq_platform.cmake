include_guard(GLOBAL)

add_library(barezynq_platform INTERFACE)

target_compile_options(barezynq_platform
    INTERFACE
    -mcpu=cortex-a9
    -marm
    -mfloat-abi=hard
    -mfpu=neon
    -ffunction-sections
    -fdata-sections
    -fstack-usage
    -mno-unaligned-access
    -fno-builtin
    -Wall
    -Wextra
    -Wshadow
    -Wpedantic
    -Wdouble-promotion
    -Wno-unused-parameter
    -Wno-unused-function
    "$<$<COMPILE_LANGUAGE:ASM>:-x>"
    "$<$<COMPILE_LANGUAGE:ASM>:assembler-with-cpp>"
)

target_compile_features(barezynq_platform
    INTERFACE
    c_std_23
)

target_link_options(barezynq_platform
    INTERFACE
    -mcpu=cortex-a9
    -marm
    -mfloat-abi=hard
    -mfpu=neon
    --specs=nano.specs
    -nostartfiles
    -Wl,--gc-sections
    -Wl,--print-memory-usage
    -Wl,--no-warn-rwx-segments
)
