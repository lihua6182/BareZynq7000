add_executable(ocm_bench)

target_sources(ocm_bench
    PRIVATE
    main.c
    ../dfu_app/dfu_header.c
)

target_link_libraries(ocm_bench
    PRIVATE
    board
    app_runtime
    soc
    driver
    lzma
    barezynq_platform
)

barezynq_gcc_arm_gen_binary(
    ocm_bench
    "${PROJECT_SOURCE_DIR}/scripts/linker/flash_dfu_app.ld"
)
