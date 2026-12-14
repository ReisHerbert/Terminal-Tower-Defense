cmake_minimum_required(VERSION 3.16)
project(TerminalTowerDefense C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# --- Baixa e configura o Raylib automaticamente ---
include(FetchContent)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 5.5
        GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(raylib)

# --- 1. Executavel Terminal (Garantido) ---
set(CORE_SOURCES
        src/mapas/mapa.c
        src/entidades/entidades.c
        src/jogo/jogo.c
        src/ranking/ranking.c
)

add_executable(tower_defense src/main.c ${CORE_SOURCES}
        src/main_gui.c
        src/gui/render_mapa.h
        src/gui/render_mapa.c
        src/gui/hud_compra.h
        src/gui/hud_compra.c)
target_include_directories(tower_defense PRIVATE "${CMAKE_SOURCE_DIR}/src")

# --- 2. Executavel Interface Grafica (Raylib) ---
file(GLOB_RECURSE GUI_SOURCES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/src/gui/*.c")
add_executable(tower_defense_gui src/main_gui.c ${CORE_SOURCES} ${GUI_SOURCES})
target_include_directories(tower_defense_gui PRIVATE "${CMAKE_SOURCE_DIR}/src")
target_link_libraries(tower_defense_gui PRIVATE raylib)

# Bibliotecas necessarias no Windows (MinGW)
if(WIN32)
    target_link_libraries(tower_defense_gui PRIVATE winmm gdi32 opengl32)
endif()

if(MSVC)
    target_compile_options(tower_defense PRIVATE /W4)
    target_compile_options(tower_defense_gui PRIVATE /W4)
else()
    target_compile_options(tower_defense PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(tower_defense_gui PRIVATE -Wall -Wextra -Wpedantic)
endif()