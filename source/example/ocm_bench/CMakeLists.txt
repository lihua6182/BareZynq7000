add_executable(ocm_bench)

target_sources(ocm_bench
    PRIVATE
    main.c
    ../dfu_app/dfu_header.c
    ../../app/syscalls.c
    ../../app/sysmem.c
)

target_compile_features(ocm_bench PRIVATE c_std_23)

target_link_libraries(ocm_bench
    PRIVATE
    board
)

function_gcc_arm_gen_binary(
    ocm_bench
    "${PROJECT_SOURCE_DIR}/scripts/linker/flash_dfu_app.ld"
)
