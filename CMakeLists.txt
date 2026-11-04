cmake_minimum_required(VERSION 3.20)

project(scpt VERSION 1.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(GNUInstallDirs)

set(MYLIBBITS_DIR "/path/to/lib/code" CACHE PATH "Path to MyLibBits headers")

find_package(wxWidgets REQUIRED COMPONENTS base core adv)
include(${wxWidgets_USE_FILE})

find_path(PQXX_INCLUDE_DIR NAMES pqxx/pqxx REQUIRED)
find_library(PQXX_LIBRARY NAMES pqxx REQUIRED)
find_library(PQ_LIBRARY NAMES pq REQUIRED)

set(SCPT_BOOST_FILESYSTEM_LIBRARY "/usr/local/lib/libboost_filesystem.a" CACHE FILEPATH "Path to libboost_filesystem")

set(SCPT_GENERATED_DIR "${CMAKE_CURRENT_BINARY_DIR}/generated")
set(SCPT_ICON_RESOURCE_HEADER "${SCPT_GENERATED_DIR}/app_icon_svg_data.h")
set(SCPT_ICON_RESOURCE_SOURCE "${SCPT_GENERATED_DIR}/app_icon_svg_data.cpp")

add_custom_command(
    OUTPUT ${SCPT_ICON_RESOURCE_HEADER} ${SCPT_ICON_RESOURCE_SOURCE}
    COMMAND ${CMAKE_COMMAND}
        -DINPUT_FILE=${CMAKE_SOURCE_DIR}/icons/app_icon.svg
        -DOUTPUT_HEADER=${SCPT_ICON_RESOURCE_HEADER}
        -DOUTPUT_SOURCE=${SCPT_ICON_RESOURCE_SOURCE}
        -DSYMBOL_NAME=scpt_app_icon_svg
        -P ${CMAKE_SOURCE_DIR}/cmake/embed_binary.cmake
    DEPENDS
        ${CMAKE_SOURCE_DIR}/icons/app_icon.svg
        ${CMAKE_SOURCE_DIR}/cmake/embed_binary.cmake
    VERBATIM
)

add_custom_target(scpt_icon_resource
    DEPENDS ${SCPT_ICON_RESOURCE_HEADER} ${SCPT_ICON_RESOURCE_SOURCE}
)

set(SCPT_COMMON_SOURCES
    src/common.cpp
    src/data.cpp
    ${SCPT_ICON_RESOURCE_SOURCE}
)

set(SCPT_GUI_SOURCES
    src/scptApp.cpp
    src/scptMain.cpp
    src/AboutBox.cpp
    src/SelectBroker.cpp
    src/DetailBroker.cpp
    src/DetailStock.cpp
    src/DetailCall.cpp
    src/DetailPut.cpp
)

set(SCPT_CLI_SOURCES
    src/main_cli.cpp
    src/data_setup.cpp
)

if(WIN32)
    add_executable(scpt WIN32 ${SCPT_COMMON_SOURCES} ${SCPT_GUI_SOURCES})
else()
    add_executable(scpt ${SCPT_COMMON_SOURCES} ${SCPT_GUI_SOURCES})
endif()

add_executable(scpt_cli ${SCPT_COMMON_SOURCES} ${SCPT_CLI_SOURCES})

add_dependencies(scpt scpt_icon_resource)
add_dependencies(scpt_cli scpt_icon_resource)

foreach(target scpt scpt_cli)
    target_include_directories(${target}
        PRIVATE
            .
            include
            src
            ${SCPT_GENERATED_DIR}
            ${MYLIBBITS_DIR}
            ${PQXX_INCLUDE_DIR}
    )

    target_compile_options(${target} PRIVATE -Wall)

    target_compile_options(${target}
        PRIVATE
            $<$<CONFIG:Debug>:-g>
            $<$<CONFIG:Release>:-O2>
    )

    target_compile_definitions(${target}
        PRIVATE
            SCPT_VERSION_STR=\"${PROJECT_VERSION}\"
            $<$<CONFIG:Debug>:DEBUGGING=1>
    )

    target_link_options(${target}
        PRIVATE
            $<$<CONFIG:Release>:-s>
    )

    target_link_libraries(${target}
        PRIVATE
            ${wxWidgets_LIBRARIES}
            ${PQ_LIBRARY}
            ${PQXX_LIBRARY}
    )

    if(EXISTS "${SCPT_BOOST_FILESYSTEM_LIBRARY}")
        target_link_libraries(${target} PRIVATE "${SCPT_BOOST_FILESYSTEM_LIBRARY}")
    endif()

endforeach()

install(TARGETS scpt scpt_cli
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

