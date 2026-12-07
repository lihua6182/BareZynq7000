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
    platform
)

set(BAREZYNQ_BITSTREAM "${CMAKE_CURRENT_SOURCE_DIR}/bitstream.bin" CACHE FILEPATH
    "PL bitstream to embed in PL-enabled firmware")
set(converter "${PROJECT_SOURCE_DIR}/tools/convert_bitstream.py")
set(bitstream_c "${CMAKE_CURRENT_BINARY_DIR}/generated/board_pl_bitstream.c")
set(bitstream_h "${CMAKE_CURRENT_BINARY_DIR}/generated/board_pl_bitstream.h")
add_custom_command(
    OUTPUT "${bitstream_c}" "${bitstream_h}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/generated"
    COMMAND "${Python3_EXECUTABLE}" "${converter}" "${BAREZYNQ_BITSTREAM}" "${bitstream_c}" "${bitstream_h}"
    DEPENDS "${converter}" "${BAREZYNQ_BITSTREAM}"
    VERBATIM
)
add_library(board_bitstream STATIC EXCLUDE_FROM_ALL "${bitstream_c}")
target_link_libraries(board_bitstream PRIVATE platform)
target_include_directories(board_bitstream INTERFACE "${CMAKE_CURRENT_BINARY_DIR}")
