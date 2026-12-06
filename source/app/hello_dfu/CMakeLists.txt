add_executable(hello_dfu)

target_sources(hello_dfu
    PRIVATE
    dfu_header.c
    main.c
)

target_link_libraries(hello_dfu
    PRIVATE
    board
    runtime
    soc
    driver
    lzma
    dfu
    barezynq_platform
)

barezynq_add_firmware(
    hello_dfu
    "${PROJECT_SOURCE_DIR}/scripts/linker/flash_dfu_app.ld"
)
