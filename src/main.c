#include <stdio.h>
#include "mapas/mapa.h"
#include "entidades/entidades.h"
#include "jogo/jogo.h"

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

    char caminho[50];
    snprintf(caminho, sizeof(caminho), "mapas/mapa%d.txt", opcao);

    // roda a função e ao mesmo tempo verifica se deu certo
    if (!carregarMapa(&mapa, caminho)) {
        printf("\nerro ao carregar o mapa!");
        return 1;
    }

    exibirMapa(&mapa);

    //*--------------------------------F2 e F3--------------------------------*//

    // Catálogo de tipos de torre (valores de exemplo, ajuste ao enunciado)
    TipoTorre tipos[3] = {
        {"Canhao",   'K', 100, 20, 3},
        {"Arqueiro", 'A',  60, 10, 5},
        {"Mago",     'M', 150, 35, 2}
    };

    // Estado inicial da partida (valores de exemplo)
    EstadoJogo estado = {
        .moedas = 200,
        .pontuacao = 0,
        .fase = 1,
        .vida_castelo = 100
    };

    // Vetores dinâmicos: torres construídas e inimigos ativos
    VetorTorres torres;
    VetorInimigos inimigos;
    vt_iniciar(&torres);
    ie_iniciar(&inimigos);

    // Teste temporário 1: construir um canhão em (2, 3) e descontar o custo
    if (estado.moedas >= tipos[0].custo) {
        if (vt_adicionar(&torres, 2, 3, &tipos[0])) {
            estado.moedas -= tipos[0].custo;
        }
    }

    // Teste temporário 2: gerar 6 inimigos com vida 30, espaçados na fila
    for (int i = 0; i < 6; i++) {
        ie_adicionar(&inimigos, -i, 30);
    }
    inimigos.dados[0].ativo = 0;   // simula a morte de um inimigo

    printf("\nTorres: %d | Moedas: %d | Fase: %d | Vida do castelo: %d\n",
           torres.tamanho, estado.moedas, estado.fase, estado.vida_castelo);
    printf("Inimigos: %d (ativos: %d)\n",
           inimigos.tamanho, ie_contar_ativos(&inimigos));
    /* esperado: Torres: 1 | Moedas: 100 ...  Inimigos: 6 (ativos: 5) */

    //*------------------------------Liberação--------------------------------*//
    ie_liberar(&inimigos);
    vt_liberar(&torres);
    liberarMapa(&mapa);

    return 0;
}