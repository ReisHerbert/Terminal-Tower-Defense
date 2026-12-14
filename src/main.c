#include <stdio.h>
#include "mapas/mapa.h"
#include "entidades/entidades.h"
#include "jogo/jogo.h"
#include "ranking/ranking.h"
#define MOEDAS_INICIAIS 400

int main() {
    //*--------------------------------F1--------------------------------*//

    Mapa mapa;  // variável que vai guardar o mapa

    int opcao;
    printf("Bem-vindo ao Tower Defense!\n");    
    printf(">digite 1 para escolher o mapa 1\n");
    printf(">digite 2 para escolher o mapa 2\n");
    printf(">digite 3 para escolher o mapa 3\n");
    printf(">digite 4 para escolher o mapa 4\n");
    printf(">digite 5 para escolher o mapa 5\n");
    printf("Escolha o mapa: \n");

    // scanf devolve quantos valores leu; se não for 1, a entrada não era um número
    if (scanf("%d", &opcao) != 1 || opcao < 1 || opcao > 5) {
        printf("\nOpcao invalida! Escolha um numero de 1 a 5.\n");
        return 1;
    }

    const char *arquivo_ranking = "ranking.txt";
    char caminho[64];
    snprintf(caminho, sizeof(caminho), "mapas/mapa%d.txt", opcao);

    if (!carregarMapa(&mapa, caminho)) {
        snprintf(caminho, sizeof(caminho), "../mapas/mapa%d.txt", opcao);
        arquivo_ranking = "../ranking.txt";
        if (!carregarMapa(&mapa, caminho)) {
            printf("\nErro ao carregar o mapa (%s)!\n", caminho);
            return 1;
        }
    }

    exibirMapa(&mapa);

    //*--------------------------------F2 e F3--------------------------------*//

    // Catálogo de tipos de torre (valores de exemplo, ajuste ao enunciado)
    TipoTorre tipos[3] = {
        {"Canhao",   'K', 350, 20, 3},
        {"Arqueiro", 'A',  220, 10, 5},
        {"Mago",     'M', 600, 35, 2}
    };

    // Estado inicial da partida (valores de exemplo)
    EstadoJogo estado = {
        .moedas = MOEDAS_INICIAIS,
        .pontuacao = 0,
        .fase = 1,
        .vida_castelo = 100
    };

    // Vetores dinâmicos: torres construídas e inimigos ativos
    VetorTorres torres;
    VetorInimigos inimigos;
    vt_iniciar(&torres);
    ie_iniciar(&inimigos);

    // Executando o jogo
    executarJogo(&mapa, tipos, 3, &estado, &torres, &inimigos);

    //*--------------------------------Ranking-----------------------------*//
    char nome_jogador[50];
    printf("\n=== FIM DE JOGO ===\n");
    printf("Pontuacao final: %d | Fase alcancada: %d\n", estado.pontuacao, estado.fase);
    printf("Digite seu nome para salvar no ranking: ");
    scanf(" %49[^\n]", nome_jogador);

    if (!registrarPontuacao(arquivo_ranking, nome_jogador, estado.pontuacao, estado.fase)) {
        printf("Erro ao salvar pontuacao no ranking!\n");
    }

    exibirRanking(arquivo_ranking);

    //*------------------------------Liberação--------------------------------*//
    ie_liberar(&inimigos);
    vt_liberar(&torres);
    liberarMapa(&mapa);

    return 0;
}