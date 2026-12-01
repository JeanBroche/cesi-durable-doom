cmake_minimum_required(VERSION 3.20)

project(RecycleDoom CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include_directories(src/includes)

find_package(SDL2 REQUIRED)

add_executable(rdoom src/main.cpp)

target_link_libraries(rdoom PRIVATE SDL2::SDL2)