add_library(dfu_image OBJECT)

target_sources(dfu_image
    PRIVATE
    dfu_image.c
)

target_include_directories(dfu_image
    PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}"
)

target_link_libraries(dfu_image
    PUBLIC
    soc
    PRIVATE
    barezynq_platform
)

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
