#include "gui/hud_compra.h"
#include <stddef.h>

//funcoes auxiliares internas para manter o desenho e o clique 100% alinhados
static Rectangle obterRetanguloBotaoTorre(int indice, int qt_tipos) {
    //devolve um rectangle p o botao da torre na posicao indice (0, 1, 2), sabendo o total de torres (qt_tipos)
    float larg_tela = (float)GetScreenWidth();  //largura total da tela
    float larg_iniciar = 155.0f;                //largura do botao de iniciar onda
    float larg_torre   = 150.0f;                //largura dos botoes das torres
    float espaco       = 10.0f;                 //espaco entre um botao e outro

    //posiciona da direita para a esquerda, antes do botao "INICIAR ONDA"
    float inicio_botoes = larg_tela - 15.0f - larg_iniciar - espaco - (qt_tipos * (larg_torre + espaco));
    float x = inicio_botoes + indice * (larg_torre + espaco);

    //retornando o botao retangular na tela
    return (Rectangle){x, 10.0f, larg_torre, (float)(HUD_ALTURA - 20) };
}

static Rectangle obterRetanguloBotaoIniciar(void) {
    //calcula o retangulo do botao "INICIAR ONDA" (n precisa de parametros pq existe apenas um botao desse)
    float larg_tela = (float)GetScreenWidth();  //largura total da tela
    float larg_iniciar = 155.0f;                //largura do botao de iniciar

    //retornando o botao retangular na tela
    return (Rectangle){ larg_tela - 15.0f - larg_iniciar, 10.0f, larg_iniciar, (float)(HUD_ALTURA - 20) };
}

void desenharHudSuperior(const EstadoJogo *estado, const TipoTorre *catalogo, int qt_tipos, int torre_selecionada, int em_onda) {
    if (estado == NULL || catalogo == NULL) return;    //verificacao de seguranca

    int larg_tela = GetScreenWidth();    //pegando a largura da tela dependendo do tamanho dela

    //fundo escuro da barra superior e linha divisoria com o mapa
    DrawRectangle(0, 0, larg_tela, HUD_ALTURA, (Color){35, 39, 46, 255});
    DrawLine(0, HUD_ALTURA, larg_tela, HUD_ALTURA, BLACK);

    //status do jogo no lado esquerdo
    DrawText(TextFormat("FASE: %d   VIDA: %d   MOEDAS: %d   PONTOS: %d",
                        estado->fase, estado->vida_castelo, estado->moedas, estado->pontuacao),
                        15, 22, 18, WHITE);

    //se a onda tiver rodando, mostra so o aviso e esconde os botoes de compra
    if (em_onda) {
        DrawText("ONDA EM ANDAMENTO...", larg_tela - 260, 22, 18, GOLD);
        return;
    }

    //desenha os botoes de cada tipo de torre
    for (int i = 0; i < qt_tipos; i++) {
        Rectangle botao = obterRetanguloBotaoTorre(i, qt_tipos);  //desenhando o botao na tela
        int pode_pagar = (estado->moedas >= catalogo[i].custo);         //verificando se a pessoa consegue pagar pelas torres

        Color cor_fundo = (Color){60, 66, 78, 255};
        if (i == torre_selecionada) {
            cor_fundo = DARKGREEN; //destaca a torre selecionada no momento
        } else if (!pode_pagar) {
            cor_fundo = (Color){45, 45, 45, 255}; //escurece se nao tiver moedas suficientes
        }

        DrawRectangleRec(botao, cor_fundo);   //desenhando os botoes das torres e a borda deles
        DrawRectangleLinesEx(botao, (i == torre_selecionada) ? 2.5f : 1.0f, (i == torre_selecionada) ? GREEN : LIGHTGRAY);

        Color cor_texto = pode_pagar ? WHITE : GRAY;     //muda a cor do texto dos botoes dependendo se tem dinheiro ou nao
        //escrevendo o conteudo de cada botao de torre
        DrawText(TextFormat("[%c] %s", catalogo[i].simbolo, catalogo[i].nome), (int)botao.x + 10, (int)botao.y + 6, 14, cor_texto);
        DrawText(TextFormat("Custo: %d", catalogo[i].custo), (int)botao.x + 10, (int)botao.y + 24, 13, pode_pagar ? GOLD : GRAY);
    }

    //desenha o botao "INICIAR ONDA" igual desenhou os outros ali em cima
    Rectangle botao_iniciar = obterRetanguloBotaoIniciar();
    DrawRectangleRec(botao_iniciar, (Color){210, 105, 30, 255});
    DrawRectangleLinesEx(botao_iniciar, 1.5f, GOLD);
    DrawText("INICIAR ONDA", (int)botao_iniciar.x + 18, (int)botao_iniciar.y + 14, 15, WHITE);
}

int processarCliquesCompra(const Mapa *mapa, const TipoTorre *catalogo, int qt_tipos, EstadoJogo *estado, VetorTorres *torres, int *torre_selecionada) {
    if (mapa == NULL || catalogo == NULL || estado == NULL || torres == NULL || torre_selecionada == NULL) return 0; //verificacao de seguranca

    //so executa algo no frame em q o botao esquerdo do mouse foi clicado
    if (!IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) return 0;

    //captura a largura atual da janela em pixels p q a barra se estique de ponta a ponta
    Vector2 mouse = GetMousePosition();

    //se clicar dentro da barra superior (HUD)
    if (mouse.y < HUD_ALTURA) {
        //verifica se clicou no botao "INICIAR ONDA"
        if (CheckCollisionPointRec(mouse, obterRetanguloBotaoIniciar())) {
            *torre_selecionada = -1;
            return 1;//avisa o main_gui.c p comecar a onda
        }

        //verifica se clicou em algum botao de torre
        for (int i = 0; i < qt_tipos; i++) {
            if (CheckCollisionPointRec(mouse, obterRetanguloBotaoTorre(i, qt_tipos))) {
                if (*torre_selecionada == i) {
                    *torre_selecionada = -1; //clicar de novo desmarca a selecao
                } else if (estado->moedas >= catalogo[i].custo) {
                    *torre_selecionada = i;  //seleciona essa torre
                }
                return 0;
            }
        }
        return 0;
    }

    //se clicar no tabuleiro com uma torre selecionada
    if (*torre_selecionada >= 0 && *torre_selecionada < qt_tipos) {
        float cel_w = calcularLarguraCelula(mapa);    //calcula largura de cada celula
        float cel_h = calcularAlturaCelula(mapa);     //calcula altura de cada celula
        if (cel_w <= 0.0f || cel_h <= 0.0f) return 0; //evita divisao por zero

        int col = (int)(mouse.x / cel_w);                //converte as coordenadas do clique em pixels para os índices inteiros
        int lin = (int)((mouse.y - HUD_ALTURA) / cel_h); // da matriz do mapa, descontando HUD_ALTURA no eixo vertical

        const TipoTorre *tipo = &catalogo[*torre_selecionada];  //criando um atalho apontando pros tipos de torre selecionados

        if (estado->moedas >= tipo->custo && terrenoLivreParaTorre(mapa, torres, lin, col)) {
            if (vt_adicionar(torres, lin, col, tipo)) {                                               //ve se o jogador ta no tabuleiro na grama livre
                estado->moedas -= tipo->custo;                                                            //ve se o jogador tem moedas suficientes
                //se quiser permitir colocar varias torres seguidas enquanto tiver moedas, so desmarca quando acabar o dinheiro:
                if (estado->moedas < tipo->custo) {
                    *torre_selecionada = -1;         //se nao tiver moeda p comprar torre, nao deixa ele selecionar nem botar torres
                }
            }
        }
    }
    return 0;
}
