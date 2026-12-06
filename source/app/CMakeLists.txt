add_executable(app)

target_sources(app
    PRIVATE
    main.c
)

target_link_libraries(app
    PRIVATE
    board
    runtime
    soc
    driver
    lzma
    barezynq_platform
)

barezynq_add_firmware(
    app
    "${PROJECT_SOURCE_DIR}/scripts/linker/flash_xip.ld"
)
barezynq_validate_boot_header(app)
