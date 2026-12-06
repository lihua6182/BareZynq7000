add_library(board INTERFACE)

target_sources(board
    INTERFACE
    board.c
    board_pl.c
    board_rtt.c
    board_usb.c
)

target_include_directories(board
    INTERFACE
    "${CMAKE_CURRENT_SOURCE_DIR}"
)

target_link_libraries(board
    INTERFACE
    soc
    driver
    lzma
    barezynq_platform
)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/board_pl_bitstream.c")
    target_sources(board INTERFACE board_pl_bitstream.c)
else()
    message(WARNING "board_pl_bitstream.c missing: run the Bitstream task")
endif()
