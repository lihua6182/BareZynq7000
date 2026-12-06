add_library(app_runtime OBJECT)

target_sources(app_runtime
    PRIVATE
    syscalls.c
    sysmem.c
)

target_compile_features(app_runtime PRIVATE c_std_23)

add_executable(app)

target_sources(app
    PRIVATE
    main.c
)

target_compile_features(app PRIVATE c_std_23)

target_link_libraries(app
    PRIVATE
    board
    app_runtime
    soc
    driver
    lzma
)

function_gcc_arm_gen_binary(
    app
    "${PROJECT_SOURCE_DIR}/scripts/linker/flash_xip.ld"
)
function_validate_boot_header(app)
