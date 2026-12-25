cmake_minimum_required(VERSION 3.21)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_VISIBILITY_PRESET hidden)

set(GEODE_PACKAGE_ZSTD ON)

project(RateUtilities VERSION 1.0.2)

include(FetchContent)

# Fetch the public Server API headers from the matching development branch.
FetchContent_Declare(server_api_headers
    GIT_REPOSITORY https://github.com/Matheus809090/server-api.git
    GIT_TAG work/gd-2.2091
    GIT_SHALLOW TRUE
)
FetchContent_GetProperties(server_api_headers)
if (NOT server_api_headers_POPULATED)
    FetchContent_Populate(server_api_headers)
endif()

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.cpp)
add_library(${PROJECT_NAME} SHARED ${SOURCES})

if (NOT DEFINED ENV{GEODE_SDK})
    message(FATAL_ERROR "Unable to find Geode SDK! Please define GEODE_SDK environment variable to point to Geode")
else()
    message(STATUS "Found Geode: $ENV{GEODE_SDK}")
endif()

target_include_directories(${PROJECT_NAME} PRIVATE src include ${server_api_headers_SOURCE_DIR}/include)
add_subdirectory($ENV{GEODE_SDK} ${CMAKE_CURRENT_BINARY_DIR}/geode)

setup_geode_mod(${PROJECT_NAME} EXTERNALS km7dev.server_api:4.1.0)
