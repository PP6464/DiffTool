cmake_minimum_required(VERSION 4.2)
project(diff_tool)

set(CMAKE_CXX_STANDARD 17)
add_compile_options(-Wall -Wextra -Wpedantic)

add_executable(diff_tool src/main.cpp
        src/read_files.cpp
        src/read_files.h
        src/diff.cpp
        src/diff.h)
