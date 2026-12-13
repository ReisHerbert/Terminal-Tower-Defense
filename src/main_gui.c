#include "raylib.h"
#include "mapas/mapa.h"
#include "entidades/entidades.h"
#include "jogo/jogo.h"
#include "ranking/ranking.h"

int main(void) {
    const int larguraTela = 1280;
    const int alturaTela = 620;

    InitWindow(larguraTela, alturaTela, "Terminal Tower Defense - GUI");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("Raylib funcionando! Pronto para dividir as tarefas.", 340, 290, 22, DARKGRAY);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}