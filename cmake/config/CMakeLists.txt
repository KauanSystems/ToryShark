# cmake/config/CMakeLists.txt

configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/${HEADER_PROG}.in"
    "${CMAKE_BINARY_DIR}/${FILE_NAME}/${HEADER_NAME}"
    @ONLY
)

configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/makefile.in"
    "${CMAKE_BINARY_DIR}/makefile.env"
    @ONLY
)

file(READ "${LOGO_FILE}" LOGO_CONTENT)

configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/${HEADER_PROG_II}.in"
    "${CMAKE_BINARY_DIR}/${FILE_NAME}/${HEADER_NAME_II}"
    @ONLY
)