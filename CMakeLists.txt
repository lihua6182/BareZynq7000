cmake_minimum_required(VERSION 3.24...4.0)

project(BareZynq7000 LANGUAGES C ASM)

if(NOT CMAKE_CROSSCOMPILING)
    message(FATAL_ERROR "Cross toolchain required: use a configure preset")
endif()

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/scripts/cmake")

include(barezynq_gcc_arm_gen_binary)
include(barezynq_validate_boot_header)
include(barezynq_platform)

get_property(_is_multi_config GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)
if(NOT _is_multi_config AND NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type")
    set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS Debug Release RelWithDebInfo MinSizeRel)
    message(STATUS "Build type: Debug")
endif()
unset(_is_multi_config)

add_subdirectory(source)
