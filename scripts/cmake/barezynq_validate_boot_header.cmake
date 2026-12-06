include_guard(GLOBAL)

find_package(Python3 REQUIRED COMPONENTS Interpreter)

set(BOOT_HEADER_SCRIPT "${CMAKE_CURRENT_LIST_DIR}/../../tools/validate_boot_header.py")
get_filename_component(BOOT_HEADER_SCRIPT "${BOOT_HEADER_SCRIPT}" ABSOLUTE)

function(barezynq_validate_boot_header target)
    add_custom_command(TARGET "${target}" POST_BUILD
        COMMAND "${Python3_EXECUTABLE}" "${BOOT_HEADER_SCRIPT}"
            "$<TARGET_FILE_DIR:${target}>/${target}.bin"
        VERBATIM
    )
endfunction()
