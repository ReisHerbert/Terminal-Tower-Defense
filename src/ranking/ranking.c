#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ranking/ranking.h"

int registrarPontuacao(const char *caminho_arquivo, const char *nome, int pontos, int score_max) {
    //essa funcao so le o arquivo e o nome p registrar, alem de criar pra registrar o local de pontos e do score max
    FILE *arquivo = fopen(caminho_arquivo, "a");
    if (arquivo == NULL) return 0;

    fprintf(arquivo, "%s;%d;%d\n", nome, pontos, score_max);

    fclose(arquivo);
    return 1;
}

void exibirRanking(const char *caminho_arquivo) {
    //essa funcao percorre o arquivo p imprimir os dados registrados nele
    FILE *arquivo = fopen(caminho_arquivo, "r");
    if (arquivo == NULL) {
        printf("nenhuma pontuacao registrada ainda!\n");
        return;
    }

    Registro *lista = NULL;  //criando um novo vetor da lista dos dados
    int qt = 0;              //qt de registros
    Registro temp;           //variavel temporaria pra salvar
    char linha[128];
    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        if (sscanf(linha, " %49[^;\r\n];%d;%d", temp.nome, &temp.pontos, &temp.score_max) == 3) {
            Registro *aux = realloc(lista, (size_t)(qt + 1) * sizeof(Registro));
            if (aux == NULL) {
                printf("erro ao alocar memoria para o ranking!\n");
                free(lista);
                fclose(arquivo);
                return;
            }
            lista = aux;
            lista[qt] = temp;
            qt++;
        }
    }
    fclose(arquivo);
    if (qt == 0) {
        printf("ranking vazio!\n");
        return;
    }
    //bubble sort decrescente para ordenar os registros do maior pro menor
    for (int i = 0; i < qt - 1; i++) {
        for (int j = 0; j < qt - 1 - i; j++) {
            if (lista[j].pontos < lista[j + 1].pontos || (lista[j].pontos == lista[j + 1].pontos && lista[j].score_max < lista[j + 1].score_max)) {
                //se a qt de pontos for igual, desempata com o ranking maximo
                Registro aux = lista[j];
                lista[j] = lista[j + 1];
                lista[j + 1] = aux;
            }
        }
    }
    //imprimindo a lista de rankings
    for (int i = 0; i < qt; i++) {
        printf("%d. %s: \n", i+1, lista[i].nome);
        printf("    pontos: %d\n", lista[i].pontos);
        printf("    score maximo: %d\n", lista[i].score_max);
    }
    free(lista);
}
