add_executable(ocm_bench_dfu)

target_sources(ocm_bench_dfu
    PRIVATE
    main.c
)

target_link_libraries(ocm_bench_dfu
    PRIVATE
    board
    runtime
    soc
    driver
    lzma
    dfu_image
    barezynq_platform
)

barezynq_add_firmware(
    ocm_bench_dfu
    "${PROJECT_SOURCE_DIR}/scripts/linker/flash_dfu_app.ld"
)
