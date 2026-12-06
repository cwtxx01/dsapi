cmake_minimum_required(VERSION 3.28)
project(dsapi_example LANGUAGES CXX)

if(NOT TARGET dsapi::dsapi_static)
    find_package(dsapi CONFIG REQUIRED)
endif()
add_executable(dsapi_json_example json_conversion.cpp)
target_link_libraries(dsapi_json_example PRIVATE dsapi::dsapi_static)

set(_dsapi_python_scripts_dir "${CMAKE_CURRENT_SOURCE_DIR}/../scripts")
if(WIN32)
    target_sources(dsapi_json_example PRIVATE windows_example.cpp)

    target_compile_definitions(dsapi_json_example PRIVATE
        DSAPI_EXAMPLE_SCRIPTS_DIR=L"${_dsapi_python_scripts_dir}")
elseif(UNIX)
    target_sources(dsapi_json_example PRIVATE linux_example.cpp)
    target_compile_definitions(dsapi_json_example PRIVATE
        DSAPI_EXAMPLE_SCRIPTS_DIR="${_dsapi_python_scripts_dir}")
endif()

message(STATUS "DSAPI_EXAMPLE_SCRIPTS_DIR=${_dsapi_python_scripts_dir}")

if(MSVC)
    target_compile_options(dsapi_json_example PRIVATE /utf-8)
endif()
