add_executable(dfu_bootloader)

target_sources(dfu_bootloader
    PRIVATE
    main.c
    dfu.c
)

target_compile_definitions(dfu_bootloader PRIVATE BOARD_PL_ENABLE=0)

target_link_libraries(dfu_bootloader
    PRIVATE
    board
    runtime
    soc
    driver
    lzma
    dfu
    cherryusb
    barezynq_platform
)

barezynq_add_firmware(
    dfu_bootloader
    "${PROJECT_SOURCE_DIR}/scripts/linker/flash_xip.ld"
)
barezynq_validate_boot_header(dfu_bootloader)
