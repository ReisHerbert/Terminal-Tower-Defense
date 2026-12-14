#include <stdio.h>
#include "raylib.h"
#include "mapas/mapa.h"
#include "gui/render_mapa.h"

int main(void) {
    Mapa mapa;
    // Use "../mapas/mapa1.txt" se o Working Directory estiver em cmake-build-debug
    if (!carregarMapa(&mapa, "mapas/mapa1.txt") &&
        !carregarMapa(&mapa, "../mapas/mapa1.txt")) {
        fprintf(stderr, "Erro: nao foi possivel abrir mapas/mapa1.txt\n");
        return 1;
    }

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(1280, 620, "Teste Pessoa 1 - Mapa");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        desenharMapa(&mapa);

        EndDrawing();
    }

    liberarMapa(&mapa);
    CloseWindow();
    return 0;
}