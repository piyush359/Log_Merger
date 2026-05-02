cmake_minimum_required(VERSION 3.16)
project(log_merger VERSION 1.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_options(-Wall -Wextra -O2)
add_executable(log_merger
    src/main.cpp
    src/merger.cpp
    src/huffman.cpp
    src/log_parser.cpp
    src/reporter.cpp
)
target_include_directories(log_merger PRIVATE src)
