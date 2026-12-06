add_library(dfu OBJECT)

target_sources(dfu
    PRIVATE
    dfu_boot.c
)

target_include_directories(dfu
    PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}"
)

target_link_libraries(dfu
    PUBLIC
    soc
    PRIVATE
    driver
    barezynq_platform
)
