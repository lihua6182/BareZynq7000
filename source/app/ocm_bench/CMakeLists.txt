add_executable(ocm_bench)

target_sources(ocm_bench
    PRIVATE
    main.c
    ../hello_dfu/dfu_header.c
)

target_link_libraries(ocm_bench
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
    ocm_bench
    "${PROJECT_SOURCE_DIR}/scripts/linker/flash_dfu_app.ld"
)
