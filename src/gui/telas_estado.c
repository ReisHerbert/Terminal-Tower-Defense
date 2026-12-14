#include "gui/telas_estado.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Molde temporário pra guardar os dados inseridos no ranking ao final do jogo
typedef struct {
    char nome[50];
    int pontos;
    int fase;
} RegistroGui;

// Garante que o ranking seja salvo/lido na raiz do projeto, mesmo rodando de dentro de build/
static const char *resolverCaminhoRanking(void) {
    FILE *teste = fopen("mapas/mapa1.txt", "r");
    if (teste != NULL) {
        fclose(teste);
        return "ranking.txt";
    }
    return "../ranking.txt";
}

// Desenhar botoes e detectar clique do mouse
static int desenharBotao(Rectangle ret, const char *texto, Color corNormal, Color corHover) {
    Vector2 mouse = GetMousePosition();
    int hover = CheckCollisionPointRec(mouse, ret);

    DrawRectangleRec(ret, hover ? corHover : corNormal);
    DrawRectangleLinesEx(ret, 2.0f, BLACK);

    int tamFonte = 20;
    int largTexto = MeasureText(texto, tamFonte);
    // Centralizar texto
    int tx = (int)(ret.x + (ret.width - largTexto) / 2.0f);
    int ty = (int)(ret.y + (ret.height - tamFonte) / 2.0f);
    DrawText(texto, tx, ty, tamFonte, WHITE);

    return hover && IsMouseButtonPressed(MOUSE_LEFT_BUTTON); 
}

// 1. MENU INICIAL: retorna 1..5 (mapa escolhido), 6 (Ver Ranking) ou 0 (nada clicado)
int atualizarDesenharMenu(void) {

    // Centraliza o texto, protejendo o redimensionamento da janela
    int centroX = GetScreenWidth() / 2;

    const char *titulo = "TERMINAL TOWER DEFENSE";
    DrawText(titulo, centroX - MeasureText(titulo, 36) / 2, 45, 36, DARKBLUE); //tamanho e cores das fontes

    const char *sub = "Escolha um mapa para iniciar:";
    DrawText(sub, centroX - MeasureText(sub, 20) / 2, 100, 20, DARKGRAY); //tamanho e cores das fontes

    // Define tamamnho padrão dos botoões

    float btnW = 260.0f;
    float btnH = 48.0f;
    float btnX = (float)centroX - btnW / 2.0f;

    // Laço pra desenhar os 5 botões
    // Devolve o número do mapa, para prosseguir pra prox fase
    for (int i = 1; i <= 5; i++) {
        Rectangle btn = { btnX, 140.0f + (i - 1) * 58.0f, btnW, btnH };
        if (desenharBotao(btn, TextFormat("Mapa %d", i), DARKGREEN, GREEN)) {
            return i;
        }
    }
    // Desenha o botão de ver ranking
    Rectangle btnRanking = { btnX, 450.0f, btnW, btnH };
    if (desenharBotao(btnRanking, "VER RANKING", DARKBLUE, BLUE)) {
        return 6;
    }

    return 0;
}

// 2. GAME OVER: captura o nome via GetCharPressed e salva no ranking ao confirmar
int atualizarDesenharGameOver(const EstadoJogo *estado, char *nome_jogador, int max_len, int *tam_nome) {
    if (estado == NULL || nome_jogador == NULL || tam_nome == NULL) return 0;

    int centroX = GetScreenWidth() / 2;

    // Captura de texto sem scanf (nao trava a janela do Raylib)
    int tecla = GetCharPressed();
    while (tecla > 0) {
        // Ignora ';' e outros caracteres fora da tabela ASCII
        if (tecla >= 32 && tecla <= 125 && tecla != ';' && *tam_nome < max_len - 1) {
            nome_jogador[*tam_nome] = (char)tecla;
            nome_jogador[*tam_nome + 1] = '\0';
            (*tam_nome)++;
        }
        tecla = GetCharPressed();
    }
    
    // Apaga se tiver alguma letra e ja fecha a nova string
    if (IsKeyPressed(KEY_BACKSPACE) && *tam_nome > 0) {
        (*tam_nome)--;
        nome_jogador[*tam_nome] = '\0';
    }

    // Cria a composicao da tela de gameover e insert do ranking
    const char *titulo = "GAME OVER";
    DrawText(titulo, centroX - MeasureText(titulo, 44) / 2, 70, 44, RED);

    const char *placar = TextFormat("Pontuacao Final: %d  |  Fase Alcancada: %d",
                                    estado->pontuacao, estado->fase);
    DrawText(placar, centroX - MeasureText(placar, 24) / 2, 140, 24, BLACK);

    const char *instrucao = "Digite seu nome para salvar no ranking:";
    DrawText(instrucao, centroX - MeasureText(instrucao, 20) / 2, 210, 20, DARKGRAY);

    Rectangle caixa = { (float)centroX - 200.0f, 250.0f, 400.0f, 48.0f };
    DrawRectangleRec(caixa, WHITE);
    DrawRectangleLinesEx(caixa, 2.0f, DARKBLUE);
    DrawText(TextFormat("%s|", nome_jogador), (int)caixa.x + 12, (int)caixa.y + 13, 22, BLACK);

    // Cria botão de salvar
    Rectangle btnSalvar = { (float)centroX - 150.0f, 330.0f, 300.0f, 50.0f };
    int clicouSalvar = desenharBotao(btnSalvar, "SALVAR E VER RANKING", DARKGREEN, GREEN);
    
    // Verifica se clicou no botão ou apertou enter
    if (clicouSalvar || IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) {
        const char *nomeFinal = (*tam_nome > 0) ? nome_jogador : "Anonimo"; // Registra Anonimo caso o usuario n coloque nome
        registrarPontuacao(resolverCaminhoRanking(), nomeFinal, estado->pontuacao, estado->fase);
        return 1;
    }

    return 0;
}

// 3. RANKING: le o arquivo, ordena em ordem decrescente e desenha o Top 10
int atualizarDesenharRanking(const char *caminho_arquivo) {
    int centroX = GetScreenWidth() / 2;

    const char *titulo = "TOP 10 RANKING";
    DrawText(titulo, centroX - MeasureText(titulo, 36) / 2, 35, 36, DARKBLUE);

    // Tenta abrir o arquivo pelo parâmetro recebido, caso não consiga tenta abrir pelo formato antigo
    FILE *arquivo = (caminho_arquivo != NULL) ? fopen(caminho_arquivo, "r") : NULL;
    if (arquivo == NULL) {
        arquivo = fopen(resolverCaminhoRanking(), "r");
    }

    // Inicializa a lista
    RegistroGui *lista = NULL;
    int qt = 0;

    // Lê as linhas do arquivo de ranking tacando pro temp e dps taca pra lista caso esteja tudo correto
    if (arquivo != NULL) {
        char linha[128];
        RegistroGui temp;
        while (fgets(linha, sizeof(linha), arquivo) != NULL) {
            if (sscanf(linha, " %49[^;\r\n];%d;%d", temp.nome, &temp.pontos, &temp.fase) == 3) {
                RegistroGui *aux = realloc(lista, (size_t)(qt + 1) * sizeof(RegistroGui));
                if (aux == NULL) break;
                lista = aux;
                lista[qt++] = temp; //Copia a ficha temp para lista[0].
                                    //Soma +1 em qt (agora qt vale 1)
            }
        }
        fclose(arquivo);
    }

    // Bubble Sort decrescente por pontos (desempate por fase)
    for (int i = 0; i < qt - 1; i++) {
        for (int j = 0; j < qt - 1 - i; j++) {
            if (lista[j].pontos < lista[j + 1].pontos ||
                (lista[j].pontos == lista[j + 1].pontos && lista[j].fase < lista[j + 1].fase)) {
                RegistroGui tmp = lista[j];
                lista[j] = lista[j + 1];
                lista[j + 1] = tmp;
            }
        }
    }

    // Se n tive ngm no ranking so fala q não tem ngm
    if (qt == 0) {
        const char *vazio = "Nenhuma pontuacao registrada ainda.";
        DrawText(vazio, centroX - MeasureText(vazio, 22) / 2, 170, 22, GRAY);

    // Caso tenha desenha na tela o top 10 do ranking com os dados tirados e organizados do ranking    
    } else {
        int limite = (qt < 10) ? qt : 10;
        for (int i = 0; i < limite; i++) {
            const char *texto = TextFormat("%2d. %-20s  |  %4d pts  |  Fase %d",
                                           i + 1, lista[i].nome, lista[i].pontos, lista[i].fase);
            DrawText(texto, centroX - 240, 105 + i * 36, 20, BLACK);
        }
    }
    
    free(lista);

    Rectangle btnVoltar = { (float)centroX - 130.0f, 520.0f, 260.0f, 48.0f };
    return desenharBotao(btnVoltar, "VOLTAR AO MENU", DARKGRAY, GRAY);
}