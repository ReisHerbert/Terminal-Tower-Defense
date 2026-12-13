#ifndef TERMINALTOWERDEFENSE_RENDER_MAPA_H
#define TERMINALTOWERDEFENSE_RENDER_MAPA_H

#include "raylib.h"
#include "mapas/mapa.h"
#include "entidades/entidades.h"
#include "jogo/jogo.h"

#define HUD_ALTURA 65  //barra superior reservada p status e compra das torres

float calcularLarguraCelula(const Mapa *mapa);  //calcular o tamanho da interface do jogo
float calcularAlturaCelula(const Mapa *mapa);   //dependendo da tela em q ele abrir

//todas as funcoes precisam entrar nos dados do mapa pra calcular a largura e a altura da celula
void desenharMapa(const Mapa *mapa);
void desenharTorres(const Mapa *mapa, const VetorTorres *torres);
void desenharInimigos(const Mapa *mapa, const VetorInimigos *inimigos, const Caminho *caminho);
void desenharDestaqueMouse(const Mapa *mapa, const VetorTorres *torres, int tem_torre_selecionada);

#endif //TERMINALTOWERDEFENSE_RENDER_MAPA_H
