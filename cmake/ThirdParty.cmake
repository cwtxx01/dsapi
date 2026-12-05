include(FetchContent)

set(_dsapi_json_exclude EXCLUDE_FROM_ALL)
if(DSAPI_INSTALL)
    # Install the dependency alongside dsapi if FetchContent builds it.
    set(JSON_Install ON)
    unset(_dsapi_json_exclude)
endif()

FetchContent_Declare(nlohmann_json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.12.0
    GIT_SHALLOW TRUE
    SYSTEM
    ${_dsapi_json_exclude}
    FIND_PACKAGE_ARGS 3.12.0 EXACT
)

FetchContent_MakeAvailable(
    nlohmann_json
)

if(DSAPI_TEST)
    FetchContent_Declare(GTest
        URL https://github.com/google/googletest/releases/download/v1.18.0/googletest-1.18.0.tar.gz
        URL_HASH SHA256=6e3191c1455468b3fc35a417fb565c1c5071aee1b7e7f85e30cf48a98d37d8b5
        SYSTEM
        EXCLUDE_FROM_ALL
        FIND_PACKAGE_ARGS 1.18.0 EXACT
    )

    FetchContent_MakeAvailable(
        GTest
    )
endif()