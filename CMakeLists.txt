cmake_minimum_required(VERSION 3.24)

project(BareZynq7000 C ASM)

if(NOT CMAKE_CROSSCOMPILING)
    message(FATAL_ERROR "Cross toolchain required: use a configure preset")
endif()

include("${CMAKE_SOURCE_DIR}/scripts/cmake/function_gcc_arm_gen_binary.cmake")
include("${CMAKE_SOURCE_DIR}/scripts/cmake/function_validate_boot_header.cmake")
include("${CMAKE_SOURCE_DIR}/scripts/cmake/platform.cmake")

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Choose the type of build." FORCE)
    message(STATUS "No build type specified; using Debug")
endif()

add_subdirectory(source)
