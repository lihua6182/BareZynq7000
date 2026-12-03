add_executable(dfu_bootloader)

target_sources(dfu_bootloader
    PRIVATE
    main.c
    dfu.c
    ../../app/syscalls.c
    ../../app/sysmem.c
)

target_compile_features(dfu_bootloader PRIVATE c_std_23)
target_compile_definitions(dfu_bootloader PRIVATE BOARD_PL_ENABLE=0)

target_link_libraries(dfu_bootloader
    PRIVATE
    board
    cherryusb
)

function_gcc_arm_gen_binary(
    dfu_bootloader
    "${PROJECT_SOURCE_DIR}/scripts/linker/flash_xip.ld"
)
function_validate_boot_header(dfu_bootloader)
