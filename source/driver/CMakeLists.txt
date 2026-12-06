add_library(driver OBJECT)

target_sources(driver
    PRIVATE
    zynq_cache.c
    zynq_mio.c
    zynq_uart.c
    zynq_usb.c
    zynq_i2c.c
    zynq_dma.c
    zynq_pcap.c
    zynq_qspi.c
)

target_include_directories(driver
    PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}"
)

target_compile_features(driver PRIVATE c_std_23)

target_link_libraries(driver
    PUBLIC
    soc
)
