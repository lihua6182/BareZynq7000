add_executable(app_dfu)

target_sources(app_dfu
    PRIVATE
    dfu_header.c
    main.c
)

target_link_libraries(app_dfu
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
    app_dfu
    "${PROJECT_SOURCE_DIR}/scripts/linker/flash_dfu_app.ld"
)
