add_library(soc OBJECT)

target_sources(soc
    PRIVATE
    zynq_boot_header.c
    zynq_clock.c
    zynq_tick.c
    zynq_irq.c
    zynq_startup.s
    zynq_soc.c
)

target_include_directories(soc
    PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}"
)

target_link_libraries(soc
    PRIVATE
    barezynq_platform
)
