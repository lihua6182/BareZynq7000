include_guard(GLOBAL)

find_package(Python3 REQUIRED COMPONENTS Interpreter)

set(BOOT_HEADER_SCRIPT "${CMAKE_CURRENT_LIST_DIR}/../../tools/validate_boot_header.py")
get_filename_component(BOOT_HEADER_SCRIPT "${BOOT_HEADER_SCRIPT}" ABSOLUTE)

function(barezynq_add_firmware TARGET LINKER_SCRIPT)
    if(NOT DEFINED LINKER_SCRIPT OR "${LINKER_SCRIPT}" STREQUAL "")
        message(FATAL_ERROR "Linker script is not set for target ${TARGET}")
    endif()
    if(NOT EXISTS "${LINKER_SCRIPT}")
        message(FATAL_ERROR "Linker script not found: ${LINKER_SCRIPT}")
    endif()

    set_target_properties("${TARGET}" PROPERTIES
        LINK_DEPENDS "${LINKER_SCRIPT}"
        SUFFIX ".elf"
    )
    target_link_options("${TARGET}" PRIVATE
        "-T${LINKER_SCRIPT}"
        "-Wl,-Map=$<TARGET_FILE_DIR:${TARGET}>/${TARGET}.map"
    )
    if("DFU" IN_LIST ARGN)
        set(seal_script "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/../../tools/seal_dfu_image.py")
        set_property(TARGET "${TARGET}" APPEND PROPERTY LINK_DEPENDS "${seal_script}")
        add_custom_command(TARGET "${TARGET}" POST_BUILD
            COMMAND "${Python3_EXECUTABLE}" "${seal_script}"
                "${CMAKE_OBJCOPY}" "$<TARGET_FILE:${TARGET}>"
            VERBATIM
        )
    endif()
    add_custom_command(TARGET "${TARGET}" POST_BUILD
        COMMAND "${CMAKE_OBJCOPY}" "-O" "binary"
            "$<TARGET_FILE:${TARGET}>"
            "$<TARGET_FILE_DIR:${TARGET}>/${TARGET}.bin"
        COMMAND "${CMAKE_OBJCOPY}" "--gap-fill" "0" "-O" "ihex"
            "$<TARGET_FILE:${TARGET}>"
            "$<TARGET_FILE_DIR:${TARGET}>/${TARGET}.hex"
        BYPRODUCTS "${TARGET}.bin" "${TARGET}.hex"
        VERBATIM
    )
endfunction()

function(barezynq_validate_boot_header target)
    set_property(TARGET "${target}" APPEND PROPERTY LINK_DEPENDS "${BOOT_HEADER_SCRIPT}")
    add_custom_command(TARGET "${target}" POST_BUILD
        COMMAND "${Python3_EXECUTABLE}" "${BOOT_HEADER_SCRIPT}"
            "$<TARGET_FILE_DIR:${target}>/${target}.bin"
        VERBATIM
    )
endfunction()
