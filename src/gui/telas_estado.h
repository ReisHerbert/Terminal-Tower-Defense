#ifndef TERMINAL_TOWER_DEFENSE_TELAS_ESTADO_H
#define TERMINAL_TOWER_DEFENSE_TELAS_ESTADO_H

#include "raylib.h"
#include "entidades/entidades.h"
#include "ranking/ranking.h"

// Enum escolhido para facilitação de leitura do código de telas na main,
// substituindo inteiros por nomes

typedef enum {
    TELA_MENU,
    TELA_COMPRA,
    TELA_ONDA,
    TELA_GAMEOVER,
    TELA_RANKING

} TelaAtual;

// Desenha e processa cliques no Menu Inicial (escolher mapa 1 a 5 ou Ver Ranking),
// retorna o mapa escolhido (1 a 5), 6 se clicou em "Ver Ranking", ou 0 se nada foi clicado
int atualizarDesenharMenu(void);

// Tela de Game Over: captura o nome digitado pelo jogador e salva ao pressionar ENTER ou clicar em Salvar
// Retorna 1 quando o jogador confirmar e salvar no ranking
int atualizarDesenharGameOver(const EstadoJogo *estado, char *nome_jogador, int max_len, int *tam_nome);

// Tela de Ranking: carrega ranking.txt, ordena em ordem decrescente e desenha o Top 10 na tela
// Retorna 1 se o jogador clicou em "Voltar ao Menu"
int atualizarDesenharRanking(const char *caminho_arquivo);

#endif // TERMINAL_TOWER_DEFENSE_TELAS_ESTADO_H
