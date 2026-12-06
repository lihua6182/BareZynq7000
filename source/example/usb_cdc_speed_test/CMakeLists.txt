add_executable(usb_cdc_speed_test)

target_sources(usb_cdc_speed_test
    PRIVATE
    main.c
)

target_link_libraries(usb_cdc_speed_test
    PRIVATE
    board
    app_runtime
    soc
    driver
    lzma
    cherryusb
    barezynq_platform
)

barezynq_gcc_arm_gen_binary(
    usb_cdc_speed_test
    "${PROJECT_SOURCE_DIR}/scripts/linker/flash_xip.ld"
)
barezynq_validate_boot_header(usb_cdc_speed_test)
