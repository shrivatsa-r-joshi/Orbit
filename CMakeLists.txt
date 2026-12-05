
cmake_minimum_required(VERSION 3.20)

project(Orbit
    VERSION 1.0.0
    DESCRIPTION "A custom Unix shell written in C++"
    LANGUAGES CXX
)

# C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Executable
add_executable(orbit
    src/main.cpp
)

# Header directory
target_include_directories(orbit PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Compiler warnings
target_compile_options(orbit PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)
