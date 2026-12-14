#ifndef TERMINALTOWERDEFENSE_HUD_COMPRA_H
#define TERMINALTOWERDEFENSE_HUD_COMPRA_H

#include "raylib.h"
#include "mapas/mapa.h"
#include "entidades/entidades.h"
#include "jogo/jogo.h"
#include "gui/render_mapa.h"

//precisa guardar qual torre ta selecionada no momento
//(-1 quando nenhuma torre ta selecionada, ou 0, 1, 2 para o indice no vetor catalogo)

//desenha a barra superior (fase, vida, moedas, pontos e botoes de compra)
void desenharHudSuperior(const EstadoJogo *estado, const TipoTorre *catalogo, int qt_tipos,
                         int torre_selecionada, int em_onda);

//trata cliques nos botoes da barra e cliques no mapa para posicionar a torre
//retorna 1 se o jogador clicou em "Iniciar Onda", 0 caso contrario
int processarCliquesCompra(const Mapa *mapa, const TipoTorre *catalogo, int qtd_tipos,
                           EstadoJogo *estado, VetorTorres *torres, int *torre_selecionada);

#endif //TERMINALTOWERDEFENSE_HUD_COMPRA_H
