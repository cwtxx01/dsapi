cmake_minimum_required(VERSION 3.28)


project(responses
    LANGUAGES CXX
)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

option(RESPONSES_TEST "build responses test program" ON)
option(RESPONSES_INSTALL "enable responses library installation" ON)

include(GNUInstallDirs)
include(cmake/ThirdParty.cmake)

file(GLOB _src_files CONFIGURE_DEPENDS ${PROJECT_SOURCE_DIR}/src/*.cpp)

add_library(responses OBJECT ${_src_files})

target_include_directories(responses 
PUBLIC
    $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
    $<BUILD_INTERFACE:${PROJECT_BINARY_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

target_compile_features(responses PRIVATE cxx_std_17)

target_compile_options(responses 
PRIVATE
    $<$<COMPILE_LANG_AND_ID:CXX,GNU,Clang>:-Wall>
    $<$<COMPILE_LANG_AND_ID:CXX,GNU,Clang>:-Wextra>
    $<$<COMPILE_LANG_AND_ID:CXX,GNU,Clang>:-Wpedantic>
    $<$<COMPILE_LANG_AND_ID:CXX,GNU,Clang>:-Wshadow>
    $<$<COMPILE_LANG_AND_ID:CXX,GNU,Clang>:-Wundef>
    $<$<COMPILE_LANG_AND_ID:CXX,MSVC>:/W4>
)

target_link_libraries(responses
PUBLIC
    nlohmann_json::nlohmann_json
)

add_library(responses::responses ALIAS responses)

add_library(responses_static STATIC $<TARGET_OBJECTS:responses>)
target_link_libraries(responses_static PUBLIC nlohmann_json::nlohmann_json)

target_include_directories(responses_static 
PUBLIC
    $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
    $<BUILD_INTERFACE:${PROJECT_BINARY_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

add_library(responses::responses_static ALIAS responses_static)

if(RESPONSES_TEST)
    enable_testing()

    file(GLOB _test_files CONFIGURE_DEPENDS ${PROJECT_SOURCE_DIR}/tests/*.cpp)

    add_executable(responses_test ${_test_files})

    target_link_libraries(responses_test 
    PRIVATE 
        responses::responses
        GTest::gtest_main
    )

    include(GoogleTest)
    gtest_discover_tests(responses_test)
endif()

if(RESPONSES_INSTALL)

endif()