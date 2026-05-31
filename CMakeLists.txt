cmake_minimum_required(VERSION 3.20)
project(character_plugin_220201043 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(character_plugin_220201043 SHARED
    src/StudentController.cpp
)

target_include_directories(character_plugin_220201043 PRIVATE
    include
)

set_target_properties(character_plugin_220201043 PROPERTIES
    OUTPUT_NAME "character_plugin_220201043"
    PREFIX ""
)