add_executable(hello)

target_sources(hello
    PRIVATE
    main.c
)

target_link_libraries(hello
    PRIVATE
    board
    runtime
    soc
    driver
    lzma
    barezynq_platform
)

barezynq_add_firmware(
    hello
    "${PROJECT_SOURCE_DIR}/scripts/linker/flash_xip.ld"
)
barezynq_validate_boot_header(hello)
