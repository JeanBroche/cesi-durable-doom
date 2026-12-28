cmake_minimum_required(VERSION 3.20)

project(RecycleDoom CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_INTERPROCEDURAL_OPTIMIZATION TRUE)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

include_directories(src/includes)

find_package(SDL2 REQUIRED)
find_package(SDL2_ttf REQUIRED)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "src/**/*.cpp")
list(FILTER SOURCES EXCLUDE REGEX "src/main\\.cpp$")
add_executable(rdoom src/main.cpp ${SOURCES})

target_link_libraries(rdoom PRIVATE SDL2::SDL2 SDL2_ttf::SDL2_ttf)
target_compile_definitions(rdoom PRIVATE SDL_MAIN_HANDLED)

add_custom_command(TARGET rdoom POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:rdoom>/assets
)