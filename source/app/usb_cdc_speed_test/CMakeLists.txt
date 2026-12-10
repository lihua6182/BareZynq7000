add_executable(usb_cdc_speed_test
    main.c
)

target_compile_definitions(usb_cdc_speed_test
    PRIVATE
    BOARD_PL_ENABLE=0
)

target_link_libraries(usb_cdc_speed_test
    PRIVATE
    board
    board_bitstream
    runtime
    soc
    driver
    lzma
    cherryusb
    platform
)

barezynq_add_firmware(
    usb_cdc_speed_test
    "${PROJECT_SOURCE_DIR}/cmake/linker/flash_xip.ld"
)
barezynq_validate_boot_header(
    usb_cdc_speed_test
)
