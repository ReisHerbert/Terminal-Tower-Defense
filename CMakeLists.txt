cmake_minimum_required(VERSION 3.16)
project(TerminalTowerDefense C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/src/*.c")

add_executable(tower_defense ${SOURCES}
        src/ranking/ranking.c
        src/ranking/ranking.h)
target_include_directories(tower_defense PRIVATE "${CMAKE_SOURCE_DIR}/src")

if(MSVC)
    target_compile_options(tower_defense PRIVATE /W4)
else()
    target_compile_options(tower_defense PRIVATE -Wall -Wextra -Wpedantic)
endif()