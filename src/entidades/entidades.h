//
// Created by Pedro Matos on 28/11/2026.
//

#ifndef TERMINALTOWERDEFENSE_ENTIDADES_H
#define TERMINALTOWERDEFENSE_ENTIDADES_H
#define MAX_NOME 32


typedef struct {
    char nome[MAX_NOME];
    char simbolo;
    int custo;
    int dano;
    int alcance;
} TipoTorre;

typedef struct {
    int x, y;
    const TipoTorre *tipo;
} TorrePosicionada;

typedef struct {
    int indice_caminho;
    int vida;
    int ativo;
} Inimigo;

typedef struct {
    int moedas;
    int pontuacao;
    int fase;
    int vida_castelo;
} EstadoJogo;

typedef struct {
    char nome[MAX_NOME];
    int pontuacao;
 } EntradaRanking;

typedef struct {
    TorrePosicionada *dados;
    int tamanho;
    int capacidade;
} VetorTorres;

void vt_iniciar(VetorTorres *v);
int vt_adicionar(VetorTorres *v, int x, int y, const TipoTorre *tipo);
void vt_liberar(VetorTorres *v);


typedef struct {
    Inimigo *dados;
    int tamanho;
    int capacidade;
} VetorInimigos;

void ie_iniciar(VetorInimigos *v);
int  ie_adicionar(VetorInimigos *v, int indice_caminho, int vida);
int  ie_contar_ativos(const VetorInimigos *v);
void ie_limpar(VetorInimigos *v);
void ie_liberar(VetorInimigos *v);


#endif //TERMINALTOWERDEFENSE_ENTIDADES_H