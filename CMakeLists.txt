cmake_minimum_required(VERSION 3.23)

find_package(Python3 3.4 REQUIRED)
find_program(GIT git REQUIRED)

# Ensure godot-cpp submodule has been updated
if(NOT EXISTS "${CMAKE_CURRENT_LIST_DIR}/externals/godot-cpp/src")
    message(NOTICE "godot-cpp bindings source not found")
    message(NOTICE "initializing/updating the godot-cpp submodule...")

    # update the c++ bindings submodule to populate it with the necessary source for the library
    execute_process(
        COMMAND git submodule update --init externals/godot-cpp
        WORKING_DIRECTORY ${CMAKE_CURRENT_LIST_DIR}
        COMMAND_ERROR_IS_FATAL ANY
    )
endif()
add_subdirectory(externals/godot-cpp SYSTEM)

# Ensure godot-cpp submodule has been updated
if(NOT EXISTS "${CMAKE_CURRENT_LIST_DIR}/externals/liblsl/src")
    message(NOTICE "liblsl source not found")
    message(NOTICE "initializing/updating the liblsl submodule...")

    # update the c++ bindings submodule to populate it with the necessary source for the library
    execute_process(
        COMMAND git submodule update --init externals/liblsl
        WORKING_DIRECTORY ${CMAKE_CURRENT_LIST_DIR}
        COMMAND_ERROR_IS_FATAL ANY
    )
endif()
add_subdirectory(externals/liblsl SYSTEM)

project(
    lsl-godot
    VERSION 1.0
    LANGUAGES CXX
    DESCRIPTION "Lab Streaming Layer GDExtension for Godot"
    HOMEPAGE_URL "https://github.com/SnubbishShrub/LSL-GDExtension"
)

add_library(${PROJECT_NAME} SHARED)

target_sources(${PROJECT_NAME}
    PRIVATE
        src/LSL_Nodes/lsl_input_node.cpp
        src/LSL_Nodes/lsl_input_node.h
        src/LSL_Nodes/lsl_output_node.cpp
        src/LSL_Nodes/lsl_output_node.h
        src/register.cpp 
        src/register.h
)

target_include_directories(${PROJECT_NAME}
    PRIVATE
        src/
        externals/godot-cpp/include
        externals/godot-cpp/include/gen
        externals/liblsl/include
)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        godot-cpp
        lsl
)

set_property(TARGET ${PROJECT_NAME} PROPERTY CXX_STANDARD 17)