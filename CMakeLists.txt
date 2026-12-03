cmake_minimum_required(VERSION 3.20)

project(RecycleDoom CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include_directories(src/includes)

find_package(SDL2 REQUIRED)
find_package(SDL2_ttf REQUIRED)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "src/**/*.cpp")
add_executable(rdoom src/main.cpp ${SOURCES})

target_link_libraries(rdoom PRIVATE SDL2::SDL2 SDL2_ttf::SDL2_ttf)
target_compile_definitions(rdoom PRIVATE ASSET_DIR="${CMAKE_SOURCE_DIR}/assets" DEFAULT_WAD="${CMAKE_SOURCE_DIR}/tests/e1m1.wad")