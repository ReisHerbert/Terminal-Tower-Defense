#include "raylib.h"
#include "mapas/mapa.h"
#include "entidades/entidades.h"
#include "jogo/jogo.h"
#include "gui/render_mapa.h"
#include "gui/hud_compra.h"

int main(void) {
    Mapa mapa;
    if (!carregarMapa(&mapa, "../mapas/mapa1.txt")) return 1;

    TipoTorre tipos[3] = {
        {"Canhao",   'K', 100, 20, 3},
        {"Arqueiro", 'A',  60, 10, 5},
        {"Mago",     'M', 150, 35, 2}
    };

    VetorTorres torres;
    vt_iniciar(&torres);
    EstadoJogo estado = {200, 0, 1, 100};
    int torre_selecionada = -1;

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(1280, 620, "Teste Pessoa 1 + Pessoa 2");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        processarCliquesCompra(&mapa, tipos, 3, &estado, &torres, &torre_selecionada);

        BeginDrawing();
        ClearBackground(RAYWHITE);

        desenharMapa(&mapa);
        desenharTorres(&mapa, &torres);
        desenharDestaqueMouse(&mapa, &torres, torre_selecionada != -1);
        desenharHudSuperior(&estado, tipos, 3, torre_selecionada, 0);

        EndDrawing();
    }

    vt_liberar(&torres);
    liberarMapa(&mapa);
    CloseWindow();
    return 0;
}