cmake_minimum_required(VERSION 3.20)

project(SimulatedExchange LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON) # Informs clangd about include path 
set(CMAKE_CXX_STANDARD 20) # C++20 may change to 23 later on
set(CMAKE_CXX_STANDARD_REQUIRED ON) # Do not fall back to older version
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(exchange 
    src/main.cpp
)

target_include_directories(exchange PRIVATE include)

target_compile_options(exchange PRIVATE 
    -Wall
    -Wextra
    -Wpedantic
    -Werror # treat warnings as errors
)

cmake_minimum_required(VERSION 3.20)
