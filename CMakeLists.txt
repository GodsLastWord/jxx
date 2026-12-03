cmake_minimum_required(VERSION 3.16)

project(
    JXX
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/bin")

add_subdirectory("jxxu")
add_subdirectory("jxxc")
add_subdirectory("jxxd")
add_subdirectory("jxxvm")
