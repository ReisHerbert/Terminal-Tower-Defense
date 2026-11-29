//
// Created by Pedro Matos on 28/11/2026.
//
#include <stdlib.h>
#include "entidades.h"

#define CAPACIDADE_INICIAL 4

void vt_iniciar(VetorTorres *v) {
    v->dados = malloc(CAPACIDADE_INICIAL * sizeof(TorrePosicionada));
    v->tamanho = 0;
    v->capacidade = (v->dados != NULL) ? CAPACIDADE_INICIAL : 0;
}

int vt_adicionar(VetorTorres *v, int x, int y, const TipoTorre *tipo) {
    if (v->tamanho == v->capacidade) {
        int nova = (v->capacidade == 0) ? CAPACIDADE_INICIAL : v->capacidade * 2;
        TorrePosicionada *tmp = realloc(v->dados, nova * sizeof(TorrePosicionada));
        if (tmp == NULL) return 0;
        v->dados = tmp;
        v->capacidade = nova;
    }
    v->dados[v->tamanho].x = x;
    v->dados[v->tamanho].y = y;
    v->dados[v->tamanho].tipo = tipo;
    v->tamanho++;
    return 1;
}

void vt_liberar(VetorTorres *v) {
    free(v->dados);
    v->dados = NULL;
    v->tamanho = 0;
    v->capacidade = 0;
}

void ie_iniciar(VetorInimigos *v) {
    v->dados = malloc(CAPACIDADE_INICIAL * sizeof(Inimigo));
    v->tamanho = 0;
    v->capacidade = (v->dados != NULL) ? CAPACIDADE_INICIAL : 0;
}

int ie_adicionar(VetorInimigos *v, int indice_caminho, int vida) {
    if (v->tamanho == v->capacidade) {
        int nova = (v->capacidade == 0) ? CAPACIDADE_INICIAL : v->capacidade * 2;
        Inimigo *tmp = realloc(v->dados, nova * sizeof(Inimigo));
        if (tmp == NULL) return 0;
        v->dados = tmp;
        v->capacidade = nova;
    }
    v->dados[v->tamanho].indice_caminho = indice_caminho;
    v->dados[v->tamanho].vida = vida;
    v->dados[v->tamanho].ativo = 1;
    v->tamanho++;
    return 1;
}

int ie_contar_ativos(const VetorInimigos *v) {
    int total = 0;
    for (int i = 0; i < v->tamanho; i++) {
        if (v->dados[i].ativo) total++;
    }
    return total;
}

void ie_limpar(VetorInimigos *v) {
    v->tamanho = 0;
}

void ie_liberar(VetorInimigos *v) {
    free(v->dados);
    v->dados = NULL;
    v->tamanho = 0;
    v->capacidade = 0;
}