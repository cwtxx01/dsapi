include(CMakePackageConfigHelpers)

set(_dsapi_cmake_install_dir "${CMAKE_INSTALL_LIBDIR}/cmake/dsapi")

if(DSAPI_INSTALL_EXAMPLE)
    install(DIRECTORY "${PROJECT_SOURCE_DIR}/examples/"
        DESTINATION "${CMAKE_INSTALL_DATADIR}/dsapi/examples"
        FILES_MATCHING PATTERN "*.cpp" PATTERN "CMakeLists.txt"
    )
    install(DIRECTORY "${PROJECT_SOURCE_DIR}/scripts/"
        DESTINATION "${CMAKE_INSTALL_DATADIR}/dsapi/scripts"
        FILES_MATCHING PATTERN "*.py" PATTERN "__pycache__" EXCLUDE
    )
endif()

install(TARGETS dsapi_static
    EXPORT dsapiTargets
    ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}"
)
install(DIRECTORY "${PROJECT_SOURCE_DIR}/include/dsapi"
    DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}"
)
install(FILES "${PROJECT_BINARY_DIR}/include/dsapi/dsapi_predef.hpp"
    DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/dsapi"
)

install(EXPORT dsapiTargets
    NAMESPACE dsapi::
    DESTINATION "${_dsapi_cmake_install_dir}"
)
configure_package_config_file(
    "${CMAKE_CURRENT_LIST_DIR}/dsapiConfig.cmake.in"
    "${PROJECT_BINARY_DIR}/dsapiConfig.cmake"
    INSTALL_DESTINATION "${_dsapi_cmake_install_dir}"
)
write_basic_package_version_file(
    "${PROJECT_BINARY_DIR}/dsapiConfigVersion.cmake"
    COMPATIBILITY ExactVersion
)
install(FILES
    "${PROJECT_BINARY_DIR}/dsapiConfig.cmake"
    "${PROJECT_BINARY_DIR}/dsapiConfigVersion.cmake"
    DESTINATION "${_dsapi_cmake_install_dir}"
)
