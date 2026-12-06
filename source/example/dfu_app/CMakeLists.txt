add_executable(dfu_app)

target_sources(dfu_app
    PRIVATE
    dfu_header.c
    main.c
)

target_link_libraries(dfu_app
    PRIVATE
    board
    app_runtime
    soc
    driver
    lzma
    barezynq_platform
)

barezynq_gcc_arm_gen_binary(
    dfu_app
    "${PROJECT_SOURCE_DIR}/scripts/linker/flash_dfu_app.ld"
)
