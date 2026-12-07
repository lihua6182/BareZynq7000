add_library(lzma OBJECT)

target_sources(lzma
    PRIVATE
    lzma/lzma_stream.c
    lzma/sdk/LzmaDec.c
)

target_include_directories(lzma
    PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/lzma"
    PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/lzma/sdk"
)

target_link_libraries(lzma
    PRIVATE
    platform
)

add_library(cherryusb OBJECT)

target_sources(cherryusb
    PRIVATE
    cherryusb/core/usbd_core.c
    cherryusb/class/cdc/usbd_cdc_acm.c
    cherryusb/class/dfu/usbd_dfu.c
    cherryusb/port/chipidea/usb_dc_chipidea.c
)

target_include_directories(cherryusb
    PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/cherryusb"
    "${CMAKE_CURRENT_SOURCE_DIR}/cherryusb/core"
    "${CMAKE_CURRENT_SOURCE_DIR}/cherryusb/common"
    "${CMAKE_CURRENT_SOURCE_DIR}/cherryusb/class/cdc"
    "${CMAKE_CURRENT_SOURCE_DIR}/cherryusb/class/dfu"
    PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/cherryusb/port/chipidea"
)

target_link_libraries(cherryusb
    PRIVATE
    platform
)
