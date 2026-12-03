add_executable(dfu_app)

target_sources(dfu_app
    PRIVATE
    dfu_header.c
    main.c
    ../../app/syscalls.c
    ../../app/sysmem.c
)

target_compile_features(dfu_app PRIVATE c_std_23)

target_link_libraries(dfu_app
    PRIVATE
    board
)

function_gcc_arm_gen_binary(
    dfu_app
    "${PROJECT_SOURCE_DIR}/scripts/linker/flash_dfu_app.ld"
)
