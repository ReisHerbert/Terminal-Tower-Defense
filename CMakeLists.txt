cmake_minimum_required(VERSION 3.16)
project(TerminalTowerDefense C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Busca automaticamente todos os arquivos .c dentro de src/ e subpastas
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/src/*.c")

add_executable(tower_defense ${SOURCES})

# Permite fazer #include "mapas/mapa.h", #include "entidades/torre.h", etc.
target_include_directories(tower_defense PRIVATE "${CMAKE_SOURCE_DIR}/src")

# Flags de aviso para pegar erros cedo
if(MSVC)
    target_compile_options(tower_defense PRIVATE /W4)
else()
    target_compile_options(tower_defense PRIVATE -Wall -Wextra -Wpedantic)
endif()