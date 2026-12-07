add_executable(hello main.c)

target_link_libraries(hello
    PRIVATE
    board
    board_bitstream
    runtime
    soc
    driver
    lzma
    platform
)

barezynq_add_firmware(
    hello
    "${PROJECT_SOURCE_DIR}/cmake/linker/flash_xip.ld"
)
barezynq_validate_boot_header(hello)
