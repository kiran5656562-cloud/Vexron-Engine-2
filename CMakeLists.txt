cmake_minimum_required(VERSION 3.18)

project(VexronEngine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(vexron-engine
    src/main.cpp
    src/board.cpp
    src/movegen.cpp
    src/evaluation.cpp
    src/search.cpp
    src/selftest.cpp
)

target_include_directories(vexron-engine PRIVATE include)

target_compile_options(vexron-engine PRIVATE
    -O2
    -Wall
    -Wextra
)
