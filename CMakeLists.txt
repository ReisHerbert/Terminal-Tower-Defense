cmake_minimum_required(VERSION 3.16)
project(TerminalTowerDefense C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Busca automaticamente todos os arquivos .c dentro de src/ e subpastas
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/src/*.c")

add_executable(tower_defense ${SOURCES}
        src/entidades/entidades.h
        src/entidades/entidades.c)

# Permite fazer #include "mapas/mapa.h", #include "entidades/torre.h", etc.
target_include_directories(tower_defense PRIVATE "${CMAKE_SOURCE_DIR}/src")

cmake_minimum_required(VERSION 3.20)
project(Terminal_Tower_Defense C)

set(CMAKE_C_STANDARD 99)

add_executable(Terminal_Tower_Defense
        src/main.c
        src/mapas/mapa.c
        src/entidades/entidades.c)

target_include_directories(Terminal_Tower_Defense PRIVATE src)

# Flags de aviso para pegar erros cedo
if(MSVC)
    target_compile_options(tower_defense PRIVATE /W4)
else()
    target_compile_options(tower_defense PRIVATE -Wall -Wextra -Wpedantic)
endif()