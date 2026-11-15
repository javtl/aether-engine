
cmake_minimum_required(VERSION 3.15)

project(AetherEngine VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(aether_engine
    src/main.cpp
)

target_compile_options(aether_engine PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)
