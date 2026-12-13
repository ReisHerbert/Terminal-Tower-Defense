#include "gui/render_mapa.h"

#include <stddef.h>

float calcularLarguraCelula(const Mapa *mapa) {
    if (mapa == NULL || mapa->qt_colunas <= 0) return 0.0f;                   //verificacao de seguranca
    return (float)GetScreenWidth() / (float)mapa->qt_colunas;                 //pega a largura total atual da janela do Raylib e divide pela qt de colunas do mapa
}

float calcularAlturaCelula(const Mapa *mapa) {
    if (mapa == NULL || mapa->qt_linhas <= 0) return 0.0f;                    //verificacao de seguranca
    return (float)(GetScreenHeight() - HUD_ALTURA) / (float)mapa->qt_linhas;  //pega a altura total atual da janela do Raylib e divide pela qt de linhas do mapa
}

//pega a matriz de caracteres ja carregada na memoria e transforma num tabuleiro colorido do raylib
void desenharMapa(const Mapa *mapa) {
    if (mapa == NULL || mapa->matriz == NULL) return;      //verificacao de seguranca

    float cel_w = calcularLarguraCelula(mapa);     //descobrir quantos pixels de largura e de altura cada celula da grade deve ter
    float cel_h = calcularAlturaCelula(mapa);      //p preencher proporcionalmente a janela atual

    for (int l = 0; l < mapa->qt_linhas; l++) {        //l->linha; controla o eixo y e anda pra baixo
        for (int c = 0; c < mapa->qt_colunas; c++) {   //c->coluna; controla o eixo x e anda pra direita

            int x = (int)(c * cel_w);               //x: posicao horizontal
            int y = (int)(HUD_ALTURA + l * cel_h);  //y: posicao vertical
            int w = (int)cel_w + 1;                 //w: largura do retangulo
            int h = (int)cel_h + 1;                 //h: altura do retangulo

            char celula = mapa->matriz[l][c];       //le o caractere q ta naquela posicao da matriz
            Color cor = LIGHTGRAY;                              //pinta o quadrado correspondente

            if (celula == '.') cor = (Color){144, 213, 130, 255};      //verde grama (terreno livre)
            else if (celula == '#') cor = BEIGE;                                  //bege (caminho dos inimigos)
            else if (celula == 'E') cor = SKYBLUE;                                //azul claro (entrada)
            else if (celula == 'C') cor = GOLD;                                   //dourado (castelo)

            DrawRectangle(x, y, w, h, cor);                                      //desenhando o quadrado preenchido
            DrawRectangleLines(x, y, w, h, (Color){80, 80, 80, 90});  //desenhando a borda da grade visual do tabuleiro

            if (celula == 'E') {
                DrawText("E", x + (int)(cel_w * 0.35f), y + (int)(cel_h * 0.25f), 20, DARKBLUE);  //escreve E dentro do quadrado de entrada no centro
            } else if (celula == 'C') {
                DrawText("C", x + (int)(cel_w * 0.35f), y + (int)(cel_h * 0.25f), 20, MAROON);    //escreve C dentro dos quadrados do castelo no centro
            }
        }
    }
}

//desenhando as defesas no centro dos pixels
void desenharTorres(const Mapa *mapa, const VetorTorres *torres) {
    if (mapa == NULL || torres == NULL || torres->dados == NULL) return;      //verificacao de seguranca

    float cel_w = calcularLarguraCelula(mapa);               //descobrir quantos pixels de largura e de altura cada celula da grade deve ter
    float cel_h = calcularAlturaCelula(mapa);                //p preencher proporcionalmente a janela atual
    float raio  = ((cel_w < cel_h) ? cel_w : cel_h) * 0.38f; //calcula o raio do circulo da torre

    for (int i = 0; i < torres->tamanho; i++) {      //percorre todas as torres ativas do tabuleiro

        int cx = (int)(torres->dados[i].y * cel_w + cel_w / 2.0f);               //calculando as coordenadas do centro (y: coluna)
        int cy = (int)(HUD_ALTURA + torres->dados[i].x * cel_h + cel_h / 2.0f);  //calculando as coordenadas do centro (x: linha)

        char simbolo = torres->dados[i].tipo->simbolo;    //acessa o caractere identificador do tipo da torre atraves do ponteiro
        Color cor_torre = DARKBLUE;
        if (simbolo == 'K') cor_torre = DARKBLUE;        //canhao
        else if (simbolo == 'A') cor_torre = DARKGREEN;  //arqueiro
        else if (simbolo == 'M') cor_torre = PURPLE;     //mago

        DrawCircle(cx, cy, raio, cor_torre);        //desenha o circulo da torre no centro
        DrawCircleLines(cx, cy, raio, BLACK);       //desenha uma borda no circulo
        DrawText(TextFormat("%c", simbolo), cx - 5, cy - 8, 16, WHITE);   //desenhando a letra de cada torre no meio
    }
}

//desenhando os inimigos ativos e a vida deles
void desenharInimigos(const Mapa *mapa, const VetorInimigos *inimigos, const Caminho *caminho) {
    if (mapa == NULL || inimigos == NULL || inimigos->dados == NULL || caminho == NULL) return;   //verificacao de seguranca

    float cel_w = calcularLarguraCelula(mapa);               //descobrir quantos pixels de largura e de altura cada celula da grade deve ter
    float cel_h = calcularAlturaCelula(mapa);                //p preencher proporcionalmente a janela atual
    float raio  = ((cel_w < cel_h) ? cel_w : cel_h) * 0.34f; //calcula o raio do circulo da torre

    for (int i = 0; i < inimigos->tamanho; i++) {            //percorre todos os inimigos da onda atual
        const Inimigo *in = &inimigos->dados[i];             //cria um ponteiro de atalho apontando pro inimigo da posicao i

        if (!in->ativo) continue;                                                        //pula inimigos derrotados
        if (in->indice_caminho < 0 || in->indice_caminho >= caminho->tamanho) continue;  //pula inimigos que ainda estao na fila antes da entrada

        Posicao p = caminho->pontos[in->indice_caminho];              //descobre em qual posicao o inimigo ta nesse turno
        int cx = (int)(p.coluna * cel_w + cel_w / 2.0f);              //converter essa posicao p logica cx cy
        int cy = (int)(HUD_ALTURA + p.linha * cel_h + cel_h / 2.0f);  //calculando as coordenadas do centro (y: coluna; x: linha)

        DrawCircle(cx, cy, raio, RED);                                       //desenha um circulo vermelho representando o inimigo
        DrawCircleLines(cx, cy, raio, MAROON);                               //desenha o contorno do circulo
        DrawText(TextFormat("%d", in->vida), cx - 9, cy - 22, 12, BLACK); //formata a vida atual do inimigo como texto e exibe
    }
}

//feedback visual na hora de posicionar torres
void desenharDestaqueMouse(const Mapa *mapa, const VetorTorres *torres, int tem_torre_selecionada) {
    if (!tem_torre_selecionada || mapa == NULL) return;

    float cel_w = calcularLarguraCelula(mapa);  //descobrir quantos pixels de largura e de altura cada celula da grade deve ter
    float cel_h = calcularAlturaCelula(mapa);   //p preencher proporcionalmente a janela atual

    Vector2 mouse = GetMousePosition();     //retorna a posicao atual do cursor do mouse na tela
    if (mouse.y < HUD_ALTURA) return;       //se o cursor tiver em cima da barra superior do HUD, encerra a funcao p n tentar calcular uma linha negativa na matriz

    int col = (int)(mouse.x / cel_w);                //converte pixels em indices da matriz (descobre qual coluna o mouse ta)
    int lin = (int)((mouse.y - HUD_ALTURA) / cel_h); //converte pixels em indices da matriz (descobre qual linha o mouse ta)

    if (lin >= 0 && lin < mapa->qt_linhas && col >= 0 && col < mapa->qt_colunas) { //garante q os indices calculados tao dentro dos limites validos do mapa
        int x = (int)(col * cel_w);               //converte os indices de volta pras coordenadas p borda encaixar direito
        int y = (int)(HUD_ALTURA + lin * cel_h);  //converte os indices de volta pras coordenadas p borda encaixar direito

        Color borda = terrenoLivreParaTorre(mapa, torres, lin, col) ? GREEN : RED;                 //quando o mouse passar em cima, identifica se pode construir la ou nao
        DrawRectangleLinesEx((Rectangle){(float)x, (float)y, cel_w, cel_h}, 3.0f, borda); //desenha a borda do quadrado selecionado
    }
}