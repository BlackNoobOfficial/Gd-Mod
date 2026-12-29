cmake_minimum_required(VERSION 3.25)

project(trigger-engine VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_VISIBILITY_PRESET hidden)

if(NOT DEFINED ENV{GEODE_SDK} OR "$ENV{GEODE_SDK}" STREQUAL "")
    message(FATAL_ERROR
        "Geode SDK not found. Set the GEODE_SDK environment variable to your Geode SDK directory."
    )
endif()

message(STATUS "Using Geode SDK: $ENV{GEODE_SDK}")

file(GLOB_RECURSE MOD_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

add_library(${PROJECT_NAME} SHARED ${MOD_SOURCES})

add_subdirectory("$ENV{GEODE_SDK}" "${CMAKE_CURRENT_BINARY_DIR}/geode")

setup_geode_mod(${PROJECT_NAME})
