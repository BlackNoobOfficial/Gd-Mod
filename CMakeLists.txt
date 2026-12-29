cmake_minimum_required(VERSION 3.16)
project(trigger-engine)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(trigger-engine MODULE
    src/main.cpp
    src/BeigeTrigger.cpp
)

target_include_directories(trigger-engine PRIVATE src)

include(Geode)