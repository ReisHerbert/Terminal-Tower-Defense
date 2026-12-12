#ifndef TERMINAL_TOWER_DEFENSE_JOGO_H
#define TERMINAL_TOWER_DEFENSE_JOGO_H

#include "mapas/mapa.h"
#include "entidades/entidades.h"

typedef struct {
    Posicao *pontos;
    int tamanho;
} Caminho;

typedef struct {
    int inimigos_derrotados;
    int dano_ao_castelo;
    int disparos_efetuados;
} ResumoTurno;

int extrairCaminho(const Mapa *mapa, Caminho *caminho);
void liberarCaminho(Caminho *caminho);

int terrenoLivreParaTorre(const Mapa *mapa, const VetorTorres *torres, int linha, int coluna);
int gerarOnda(VetorInimigos *inimigos, int fase);
ResumoTurno processarTurno(const Caminho *caminho, const VetorTorres *torres,
                           VetorInimigos *inimigos, EstadoJogo *estado);

void exibirTabuleiroJogo(const Mapa *mapa, const Caminho *caminho,
                         const VetorTorres *torres, const VetorInimigos *inimigos,
                         const EstadoJogo *estado);

void executarJogo(const Mapa *mapa, const TipoTorre *catalogo, int qtd_tipos,
                  EstadoJogo *estado, VetorTorres *torres, VetorInimigos *inimigos);

#endif // TERMINAL_TOWER_DEFENSE_JOGO_H