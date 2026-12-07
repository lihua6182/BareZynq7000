add_executable(ocm_bench_dfu main.c)

target_link_libraries(ocm_bench_dfu
    PRIVATE
    board
    board_bitstream
    runtime
    soc
    driver
    lzma
    dfu_image
    platform
)

barezynq_add_firmware(
    ocm_bench_dfu
    "${PROJECT_SOURCE_DIR}/cmake/linker/flash_xip_dfu.ld"
    DFU
)
