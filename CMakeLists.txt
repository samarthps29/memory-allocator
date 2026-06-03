cmake_minimum_required(VERSION 3.20)
project(memory-allocator)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Automatically picks up all .cpp files in src/
file(GLOB_RECURSE SOURCES "src/*.cpp")

add_executable(memory-allocator ${SOURCES})
target_include_directories(memory-allocator PRIVATE include)
