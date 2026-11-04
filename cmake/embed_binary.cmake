if(NOT DEFINED INPUT_FILE)
    message(FATAL_ERROR "INPUT_FILE is required")
endif()
if(NOT DEFINED OUTPUT_HEADER)
    message(FATAL_ERROR "OUTPUT_HEADER is required")
endif()
if(NOT DEFINED OUTPUT_SOURCE)
    message(FATAL_ERROR "OUTPUT_SOURCE is required")
endif()
if(NOT DEFINED SYMBOL_NAME)
    message(FATAL_ERROR "SYMBOL_NAME is required")
endif()

get_filename_component(_header_dir "${OUTPUT_HEADER}" DIRECTORY)
get_filename_component(_source_dir "${OUTPUT_SOURCE}" DIRECTORY)
file(MAKE_DIRECTORY "${_header_dir}")
file(MAKE_DIRECTORY "${_source_dir}")

file(READ "${INPUT_FILE}" _hex_data HEX)
string(LENGTH "${_hex_data}" _hex_len)
math(EXPR _byte_count "${_hex_len} / 2")

set(_bytes "")
if(_byte_count GREATER 0)
    math(EXPR _last_idx "${_byte_count} - 1")
    foreach(_idx RANGE 0 ${_last_idx})
        math(EXPR _offset "${_idx} * 2")
        string(SUBSTRING "${_hex_data}" ${_offset} 2 _byte)
        string(APPEND _bytes "0x${_byte},")

        math(EXPR _line_wrap "(${_idx} + 1) % 12")
        if(_line_wrap EQUAL 0)
            string(APPEND _bytes "\n")
        endif()
    endforeach()
endif()

get_filename_component(_header_name "${OUTPUT_HEADER}" NAME)

file(WRITE "${OUTPUT_HEADER}"
"#pragma once\n\nextern const unsigned char ${SYMBOL_NAME}[];\nextern const unsigned int ${SYMBOL_NAME}_len;\n")

file(WRITE "${OUTPUT_SOURCE}"
"#include \"${_header_name}\"\n\nconst unsigned char ${SYMBOL_NAME}[] = {\n${_bytes}\n};\n\nconst unsigned int ${SYMBOL_NAME}_len = ${_byte_count}u;\n")
