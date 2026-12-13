#ifndef TERMINALTOWERDEFENSE_RANKING_H
#define TERMINALTOWERDEFENSE_RANKING_H

typedef struct _Registro_ {  //armazena registros de rankings

    char nome[50];
    int pontos;
    int score_max;

}Registro;

int registrarPontuacao(const char *caminho_arquivo, const char *nome, int pontos, int score_max);

void exibirRanking(const char *caminho_arquivo);

#endif //TERMINALTOWERDEFENSE_RANKING_H
