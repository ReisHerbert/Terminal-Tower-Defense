#include <stdio.h>
#include "raylib.h"
#include "mapas/mapa.h"
#include "entidades/entidades.h"
#include "jogo/jogo.h"
#include "ranking/ranking.h"
#include "gui/render_mapa.h"
#include "gui/hud_compra.h"
#include "gui/telas_estado.h"
#define MOEDAS_INICIAIS 550

int main(void) {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(1280, 620, "Terminal Tower Defense");
    SetTargetFPS(60);

    TipoTorre tipos[3] = {
        {"Canhao",   'K', 300, 22, 3},
        {"Arqueiro", 'A',  220, 12, 5},
        {"Mago",     'M', 620, 45, 2}
    
    };

    Mapa mapa = {0};
    Caminho caminho = {0};
    VetorTorres torres;
    VetorInimigos inimigos;
    vt_iniciar(&torres);
    ie_iniciar(&inimigos);

    EstadoJogo estado = {
        .moedas = MOEDAS_INICIAIS,
        .pontuacao = 0,
        .fase = 1,
        .vida_castelo = 100
    };

    const char *arquivo_ranking = "ranking.txt";
    TelaAtual tela = TELA_MENU;
    int torre_selecionada = -1;
    float timer_turno = 0.0f;
    char nome_jogador[50] = "";
    int tam_nome = 0;

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        if (tela == TELA_MENU) {
            int escolha = atualizarDesenharMenu();

            if (escolha >= 1 && escolha <= 5) {
                liberarCaminho(&caminho);
                if (mapa.matriz != NULL) {
                    liberarMapa(&mapa);
                    mapa = (Mapa){0};
                }
                vt_liberar(&torres);
                ie_liberar(&inimigos);
                vt_iniciar(&torres);
                ie_iniciar(&inimigos);

                char arq[64];
                snprintf(arq, sizeof(arq), "mapas/mapa%d.txt", escolha);
                int carregou = carregarMapa(&mapa, arq);
                if (carregou) {
                    arquivo_ranking = "ranking.txt";
                } else {
                    snprintf(arq, sizeof(arq), "../mapas/mapa%d.txt", escolha);
                    carregou = carregarMapa(&mapa, arq);
                    if (carregou) {
                        arquivo_ranking = "../ranking.txt";
                    }
                }

                if (carregou && extrairCaminho(&mapa, &caminho)) {
                    estado = (EstadoJogo){
                        .moedas = MOEDAS_INICIAIS,
                        .pontuacao = 0,
                        .fase = 1,
                        .vida_castelo = 100
                    };
                    torre_selecionada = -1;
                    tela = TELA_COMPRA;
                }
            } else if (escolha == 6) {
                tela = TELA_RANKING;
            }
        } else if (tela == TELA_COMPRA) {
            if (processarCliquesCompra(&mapa, tipos, 3, &estado, &torres, &torre_selecionada)) {
                if (gerarOnda(&inimigos, estado.fase)) {
                    timer_turno = 0.0f;
                    tela = TELA_ONDA;
                }
            }

            desenharMapa(&mapa);
            desenharTorres(&mapa, &torres);
            desenharDestaqueMouse(&mapa, &torres, torre_selecionada != -1);
            desenharHudSuperior(&estado, tipos, 3, torre_selecionada, 0);
        } else if (tela == TELA_ONDA) {
            timer_turno += GetFrameTime();
            if (timer_turno >= 0.25f) {
                timer_turno = 0.0f;
                processarTurno(&caminho, &torres, &inimigos, &estado);

                if (estado.vida_castelo <= 0) {
                    nome_jogador[0] = '\0';
                    tam_nome = 0;
                    tela = TELA_GAMEOVER;
                } else if (ie_contar_ativos(&inimigos) == 0) {
                    estado.fase++;
                    tela = TELA_COMPRA;
                }
            }

            desenharMapa(&mapa);
            desenharTorres(&mapa, &torres);
            desenharInimigos(&mapa, &inimigos, &caminho);
            desenharHudSuperior(&estado, tipos, 3, -1, 1);
        } else if (tela == TELA_GAMEOVER) {
            if (atualizarDesenharGameOver(&estado, nome_jogador, (int)sizeof(nome_jogador), &tam_nome)) {
                tela = TELA_RANKING;
            }
        } else if (tela == TELA_RANKING) {
            if (atualizarDesenharRanking(arquivo_ranking)) {
                tela = TELA_MENU;
            }
        }

        EndDrawing();
    }

    liberarCaminho(&caminho);
    ie_liberar(&inimigos);
    vt_liberar(&torres);
    if (mapa.matriz != NULL) {
        liberarMapa(&mapa);
    }
    CloseWindow();
    return 0;
}