cmake_minimum_required(VERSION 3.21)
project(trigger-engine VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if (NOT DEFINED ENV{GEODE_SDK})
    message(FATAL_ERROR "Unable to find Geode SDK! GEODE_SDK environment variable is not set.")
else()
    message(STATUS "Found Geode: $ENV{GEODE_SDK}")
endif()

add_subdirectory($ENV{GEODE_SDK} ${CMAKE_CURRENT_BINARY_DIR}/geode)

add_library(trigger-engine MODULE
    src/main.cpp
    src/BeigeTrigger.cpp
)

target_include_directories(trigger-engine PRIVATE src)

setup_geode_mod(trigger-engine)