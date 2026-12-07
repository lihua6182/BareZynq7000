add_executable(hello_dfu main.c)

target_link_libraries(hello_dfu
    PRIVATE
    board
    board_bitstream
    runtime
    soc
    driver
    lzma
    dfu
    dfu_image
    platform
)

barezynq_add_firmware(
    hello_dfu
    "${PROJECT_SOURCE_DIR}/cmake/linker/flash_xip_dfu.ld"
    DFU
)
