cmake_minimum_required(VERSION 3.28)

set(_dsapi_version 0.0.0)
set(DSAPI_GIT_DESCRIPTION "")
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/.git")
    find_package(Git QUIET)
    if(Git_FOUND)
        execute_process(
            COMMAND "${GIT_EXECUTABLE}" describe --tags --long --always --dirty --abbrev=6
            WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
            RESULT_VARIABLE _dsapi_git_result
            OUTPUT_VARIABLE _dsapi_git_description
            OUTPUT_STRIP_TRAILING_WHITESPACE
            ERROR_QUIET
        )
        if(_dsapi_git_result STREQUAL "0")
            if(_dsapi_git_description MATCHES "^v?([0-9]+[.][0-9]+[.][0-9]+)")
                set(_dsapi_version "${CMAKE_MATCH_1}")
            endif()
            # Preserve quotes in tag names when generating the C++ string literal.
            string(REPLACE "\"" "\\\"" DSAPI_GIT_DESCRIPTION "${_dsapi_git_description}")
        endif()
    endif()
endif()

project(dsapi
    VERSION "${_dsapi_version}"
    LANGUAGES CXX
)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

option(DSAPI_TEST "build dsapi test program" ON)
option(DSAPI_EXAMPLE "build dsapi example with the library" ON)
option(DSAPI_INSTALL_EXAMPLE "install dsapi example sources and scripts" ON)
option(DSAPI_INSTALL "enable dsapi library installation" ON)

include(GNUInstallDirs)
include(cmake/ThirdParty.cmake)

configure_file(
    "cmake/dsapi_predef.hpp.in"
    "${PROJECT_BINARY_DIR}/include/dsapi/dsapi_predef.hpp"
    @ONLY
)

file(GLOB _src_files CONFIGURE_DEPENDS ${PROJECT_SOURCE_DIR}/src/*.cpp)

add_library(dsapi OBJECT ${_src_files})

target_include_directories(dsapi
PUBLIC
    $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
    $<BUILD_INTERFACE:${PROJECT_BINARY_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

target_compile_features(dsapi PUBLIC cxx_std_20)

target_compile_options(dsapi
PRIVATE
    $<$<COMPILE_LANG_AND_ID:CXX,GNU,Clang>:-Wall>
    $<$<COMPILE_LANG_AND_ID:CXX,GNU,Clang>:-Wextra>
    $<$<COMPILE_LANG_AND_ID:CXX,GNU,Clang>:-Wpedantic>
    $<$<COMPILE_LANG_AND_ID:CXX,GNU,Clang>:-Wshadow>
    $<$<COMPILE_LANG_AND_ID:CXX,GNU,Clang>:-Wundef>
    $<$<COMPILE_LANG_AND_ID:CXX,MSVC>:/W4>
)

target_link_libraries(dsapi
PUBLIC
    nlohmann_json::nlohmann_json
)

add_library(dsapi::dsapi ALIAS dsapi)

add_library(dsapi_static STATIC $<TARGET_OBJECTS:dsapi>)
target_compile_features(dsapi_static PUBLIC cxx_std_20)
target_link_libraries(dsapi_static PUBLIC nlohmann_json::nlohmann_json)

target_include_directories(dsapi_static
PUBLIC
    $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
    $<BUILD_INTERFACE:${PROJECT_BINARY_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

add_library(dsapi::dsapi_static ALIAS dsapi_static)

if(DSAPI_EXAMPLE)
    add_subdirectory(examples)
endif()

if(DSAPI_TEST)
    enable_testing()

    file(GLOB _test_files CONFIGURE_DEPENDS ${PROJECT_SOURCE_DIR}/tests/*.cpp)

    add_executable(dsapi_ut ${_test_files})

    target_link_libraries(dsapi_ut
    PRIVATE
        dsapi::dsapi_static
        GTest::gtest_main
    )

    include(GoogleTest)
    gtest_discover_tests(dsapi_ut)
endif()

if(DSAPI_INSTALL)
    include(cmake/Installation.cmake)
    if(PROJECT_IS_TOP_LEVEL)
        include(cmake/Packaging.cmake)
    endif()
endif()