// Define regras de jogo, como progresso de onda e verificação de extração do mapa
// Define as mensagens e printa elas no terminal
// Define o loop infinito de fases até a derroa (executar jogo), que agrupa todas as funcionalidades

#include <stdio.h>
#include <stdlib.h>
#include "jogo/jogo.h"

// Função auxiliar do código
static void limparBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

// Validação do caminho
// Uso de Busca em Largura (BFS) para transformar os caracteres '#' entre 'E' e 'C' em um vetor ordenado de coordenadas,
int extrairCaminho(const Mapa *mapa, Caminho *caminho) {

    // Verifica se algum ponteiro veio nulo antes de começar a funcao (erro de segmentação)
    if (mapa == NULL || mapa->matriz == NULL || caminho == NULL) return 0;

    // Inicializa a struct
    caminho->pontos = NULL;
    caminho->tamanho = 0;

    // Define variáveis curtas paras as informações extraidas
    // das funções criadas em mapa e verifica a válidade dos dados
    int linhas = mapa->qt_linhas;
    int colunas = mapa->qt_colunas;
    if (linhas <= 0 || colunas <= 0) return 0;

    Posicao ent = mapa->posicao_entrada;
    Posicao cas = mapa->posicao_castelo;

    if (ent.linha < 0 || ent.linha >= linhas || ent.coluna < 0 || ent.coluna >= colunas) return 0;
    if (cas.linha < 0 || cas.linha >= linhas || cas.coluna < 0 || cas.coluna >= colunas) return 0;
    if (mapa->matriz[ent.linha][ent.coluna] != 'E' || mapa->matriz[cas.linha][cas.coluna] != 'C') return 0;

    int total = linhas * colunas;
    int *pai = malloc((size_t)total * sizeof(int)); // vai servir pra pegar o rastro de ondes os bixos passaram
    int *fila = malloc((size_t)total * sizeof(int)); // lsita de casas ainda n exploradas
    if (pai == NULL || fila == NULL) {
        free(pai);
        free(fila);
        return 0;
    }

    // Define todas as casas como -1, dizendo q nada foi explorado ainda
    for (int i = 0; i < total; i++) {
        pai[i] = -1;
    }

    // Transforma de matriz pra vetor as coordenadas da entrada e do castelo
    int inicio = ent.linha * colunas + ent.coluna;
    int destino = cas.linha * colunas + cas.coluna;

    // "Ponteiros" de controle da fila
    int frente = 0;
    int tras = 0;
    pai[inicio] = inicio;
    fila[tras++] = inicio;

    // Vetores de deslocamento q vão servir pra validar o caminho
    const int dl[4] = {-1, 1, 0, 0};
    const int dc[4] = {0, 0, -1, 1};

    // Explorando o caminho
    while (frente < tras) {
        int atual = fila[frente++]; // retira a próxima casa da fila para analisar e avança frente
        if (atual == destino) break; // interrompe se chegar no castelo

        // desfazendo conversão 1d
        int l = atual / colunas; 
        int c = atual % colunas;

        // Testando as direções
        for (int k = 0; k < 4; k++) {
            int nl = l + dl[k];
            int nc = c + dc[k];
            if (nl < 0 || nl >= linhas || nc < 0 || nc >= colunas) continue; //se o vizinho sair das bordas

            int prox = nl * colunas + nc;
            char celula = mapa->matriz[nl][nc];

            //Se o vizinho ainda não foi visitado (-1) e é estrada ('#') ou castelo ('C'), 
            //grava atual como seu antecessor em pai[prox] e adiciona prox no final da fila
            if (pai[prox] == -1 && (celula == '#' || celula == 'C')) {
                pai[prox] = atual;
                fila[tras++] = prox;
            }
        }
    }

    if (pai[destino] == -1) {
        free(pai);
        free(fila);
        return 0;
    }

    // Montando o vetor do caminho final
    int comprimento = 0;
    for (int cur = destino; ; cur = pai[cur]) {
        comprimento++;
        if (cur == inicio) break;
    }

    caminho->pontos = malloc((size_t)comprimento * sizeof(Posicao));
    if (caminho->pontos == NULL) {
        free(pai);
        free(fila);
        return 0;
    }

    int idx = comprimento - 1;
    for (int cur = destino; ; cur = pai[cur]) {
        caminho->pontos[idx].linha = cur / colunas;
        caminho->pontos[idx].coluna = cur % colunas;
        idx--;
        if (cur == inicio) break;
    }
    caminho->tamanho = comprimento;

    free(pai);
    free(fila);
    return 1;
}

// Libera caminhos
void liberarCaminho(Caminho *caminho) {
    if (caminho == NULL) return;
    free(caminho->pontos);
    caminho->pontos = NULL;
    caminho->tamanho = 0;
}

// Valida onde torres podem ser construídas
// Devolve 1 se pode construir e 0 se não
int terrenoLivreParaTorre(const Mapa *mapa, const VetorTorres *torres, int linha, int coluna) {
    if (mapa == NULL || torres == NULL) return 0;
    if (linha < 0 || linha >= mapa->qt_linhas) return 0;
    if (coluna < 0 || coluna >= mapa->qt_colunas) return 0;
    if (mapa->matriz[linha][coluna] != '.') return 0;

    for (int i = 0; i < torres->tamanho; i++) {
        if (torres->dados[i].x == linha && torres->dados[i].y == coluna) {
            return 0;
        }
    }
    return 1;
}

// Cria ondas progressivamente maiores e mais resistentes a cada fase.
// Retorna 1 se deu certo e 0 se faltou memória
int gerarOnda(VetorInimigos *inimigos, int fase) {
    if (inimigos == NULL || fase < 1) return 0;

    ie_limpar(inimigos);
    int quantidade = 4 + (fase * 2); // quantidade de inimigos por fase
    int vida_inimigo = 30 + (fase * 50); // quantidade de vida dos inimigos por fase

    for (int i = 0; i < quantidade; i++) {
        if (!ie_adicionar(inimigos, -i, vida_inimigo)) {
            return 0;
        }
    }
    return 1;
}

// Altera os valores por turno
ResumoTurno processarTurno(const Caminho *caminho, const VetorTorres *torres,
                           VetorInimigos *inimigos, EstadoJogo *estado) {
    ResumoTurno resumo = {0, 0, 0};
    if (caminho == NULL || torres == NULL || inimigos == NULL || estado == NULL) {
        return resumo;
    }

    // 1. Movimentacao dos inimigos ao longo do caminho
    for (int i = 0; i < inimigos->tamanho; i++) {
        Inimigo *in = &inimigos->dados[i];
        if (!in->ativo) continue;

        in->indice_caminho++;
        if (in->indice_caminho >= caminho->tamanho - 1) {
            int dano = in->vida;
            estado->vida_castelo -= dano;
            if (estado->vida_castelo < 0) {
                estado->vida_castelo = 0;
            }
            resumo.dano_ao_castelo += dano;
            in->ativo = 0;
        }
    }

    if (estado->vida_castelo <= 0) {
        return resumo;
    }

    // 2. Disparos das torres (prioriza inimigo mais proximo do castelo no alcance)
    //OBS: Caso queira aumentar a quantiade de disparos de cada uma das torres, descomente
    // o código e envolva o resto dele no "for" destacado
    
    //int rajada_coletiva = (estado->fase >= 3) ? 2 : 1; // Exemplo: todas atiram 2x a partir da fase 3
    //for (int r = 0; r < rajada_coletiva; r++)
    for (int t = 0; t < torres->tamanho; t++) {
        const TorrePosicionada *torre = &torres->dados[t];
        int alcance_quad = torre->tipo->alcance * torre->tipo->alcance;
        int alvo_idx = -1;
        int maior_progresso = -1;

        for (int i = 0; i < inimigos->tamanho; i++) {
            const Inimigo *in = &inimigos->dados[i];
            if (!in->ativo) continue;
            if (in->indice_caminho < 0 || in->indice_caminho >= caminho->tamanho - 1) continue;

            Posicao pos = caminho->pontos[in->indice_caminho];
            int dl = torre->x - pos.linha;
            int dc = torre->y - pos.coluna;

            if ((dl * dl + dc * dc) <= alcance_quad) {
                if (in->indice_caminho > maior_progresso) {
                    maior_progresso = in->indice_caminho;
                    alvo_idx = i;
                }
            }
        }

        if (alvo_idx != -1) {
            Inimigo *alvo = &inimigos->dados[alvo_idx];
            alvo->vida -= torre->tipo->dano;
            resumo.disparos_efetuados++;

            if (alvo->vida <= 0) {
                alvo->ativo = 0;
                estado->pontuacao += 1;
                estado->moedas += 100;
                resumo.inimigos_derrotados++;
            }
        }
    }

    return resumo;
}

// Decide a ordem de prioridade do char q vai aparecer no terminal/tela
static char simboloNaCasa(const Mapa *mapa, const Caminho *caminho,
                            const VetorTorres *torres, const VetorInimigos *inimigos,
                            int linha, int coluna) {

    // Inimigos ativos no caminho aparecem como '@'
    if (inimigos != NULL && caminho != NULL) {
        for (int i = 0; i < inimigos->tamanho; i++) {
            const Inimigo *in = &inimigos->dados[i];
            if (!in->ativo) continue;
            if (in->indice_caminho >= 0 && in->indice_caminho < caminho->tamanho) {
                Posicao p = caminho->pontos[in->indice_caminho];
                if (p.linha == linha && p.coluna == coluna) {
                    return '@';
                }
            }
        }
    }

    // Torres posicionadas
    if (torres != NULL) {
        for (int i = 0; i < torres->tamanho; i++) {
            if (torres->dados[i].x == linha && torres->dados[i].y == coluna) {
                return torres->dados[i].tipo->simbolo;
            }
        }
    }

    return mapa->matriz[linha][coluna];
}
 // Printa o jogo em si
void exibirTabuleiroJogo(const Mapa *mapa, const Caminho *caminho,
                         const VetorTorres *torres, const VetorInimigos *inimigos,
                         const EstadoJogo *estado) {

    printf("\n============================================================\n");
    printf("FASE: %d | VIDA CASTELO: %d | MOEDAS: %d | PONTOS: %d | INIMIGOS: %d\n",
           estado->fase, estado->vida_castelo, estado->moedas,
           estado->pontuacao, ie_contar_ativos(inimigos));
    printf("============================================================\n");

    // Cabecalho de colunas (dezenas e unidades) para facilitar a escolha de coordenadas
    printf("   ");
    for (int c = 0; c < mapa->qt_colunas; c++) {
        printf("%d", c / 10);
    }
    printf("\n   ");
    for (int c = 0; c < mapa->qt_colunas; c++) {
        printf("%d", c % 10);
    }
    printf("\n");

    for (int l = 0; l < mapa->qt_linhas; l++) {
        printf("%02d ", l);
        for (int c = 0; c < mapa->qt_colunas; c++) {
            putchar(simboloNaCasa(mapa, caminho, torres, inimigos, l, c));
        }
        putchar('\n');
    }
    printf("Legenda: E=Entrada | C=Castelo | #=Caminho | .=Livre | @=Inimigo\n");
}

// Controla a fase de compra cobrindo todos os fluxos de excessão e alternativos para essa etapa
static void faseDeCompra(const Mapa *mapa, const Caminho *caminho,
                         const TipoTorre *catalogo, int qtd_tipos,
                         EstadoJogo *estado, VetorTorres *torres,
                         const VetorInimigos *inimigos) {
    while (1) {
        exibirTabuleiroJogo(mapa, caminho, torres, inimigos, estado);

        printf("\n--- FASE DE COMPRA (Fase %d) ---\n", estado->fase);
        for (int i = 0; i < qtd_tipos; i++) {
            printf("[%d] %-10s (%c) | Custo: %3d | Dano: %2d | Alcance: %d\n",
                   i + 1, catalogo[i].nome, catalogo[i].simbolo,
                   catalogo[i].custo, catalogo[i].dano, catalogo[i].alcance);
        }
        printf("[0] Iniciar onda de inimigos\n");
        printf("Escolha uma opcao: ");

        int escolha = -1;
        if (scanf("%d", &escolha) != 1) {
            limparBuffer();
            printf("Entrada invalida! Digite um numero.\n");
            continue;
        }
        limparBuffer();

        if (escolha == 0) {
            break;
        }
        if (escolha < 1 || escolha > qtd_tipos) {
            printf("Opcao de torre inexistente.\n");
            continue;
        }

        const TipoTorre *selecionada = &catalogo[escolha - 1];
        if (estado->moedas < selecionada->custo) {
            printf("Moedas insuficientes! Voce tem %d e precisa de %d.\n",
                   estado->moedas, selecionada->custo);
            continue;
        }

        int linha = -1, coluna = -1;
        printf("Digite linha e coluna para posicionar %s (ex: 2 3): ", selecionada->nome);
        if (scanf("%d %d", &linha, &coluna) != 2) {
            limparBuffer();
            printf("Coordenadas invalidas!\n");
            continue;
        }
        limparBuffer();

        if (!terrenoLivreParaTorre(mapa, torres, linha, coluna)) {
            printf("Posicao (%d, %d) invalida! Escolha um terreno livre '.' sem torre.\n",
                   linha, coluna);
            continue;
        }

        if (!vt_adicionar(torres, linha, coluna, selecionada)) {
            printf("Erro de memoria ao adicionar torre!\n");
            continue;
        }

        estado->moedas -= selecionada->custo;
        printf("Torre %s posicionada em (%d, %d)!\n", selecionada->nome, linha, coluna);
    }
}

// Roda as funções em loop
void executarJogo(const Mapa *mapa, const TipoTorre *catalogo, int qtd_tipos,
                  EstadoJogo *estado, VetorTorres *torres, VetorInimigos *inimigos) {

    // Antes de iniciar, verificar q o mapa foi carregado certinho e q é uma valido
    Caminho caminho;
    if (!extrairCaminho(mapa, &caminho)) {
        printf("Erro: nao foi possivel tracar um caminho valido de 'E' ate 'C'.\n");
        return;
    }
    // Loop principal
    while (estado->vida_castelo > 0) {
        faseDeCompra(mapa, &caminho, catalogo, qtd_tipos, estado, torres, inimigos);

        if (!gerarOnda(inimigos, estado->fase)) {
            printf("Erro de memoria ao gerar a onda da fase %d.\n", estado->fase);
            break;
        }

        int turno = 0;
        int modo_rapido = 0;

        // Laço interno dos turnos da onda
        while (ie_contar_ativos(inimigos) > 0 && estado->vida_castelo > 0) {
            turno++;
            ResumoTurno r = processarTurno(&caminho, torres, inimigos, estado);

            if (!modo_rapido || estado->vida_castelo <= 0 || ie_contar_ativos(inimigos) == 0) {
                exibirTabuleiroJogo(mapa, &caminho, torres, inimigos, estado);
                printf("Turno %d -> Disparos: %d | Abates: %d (+%d moedas) | Dano no castelo: %d\n",
                       turno, r.disparos_efetuados, r.inimigos_derrotados,
                       r.inimigos_derrotados * 100, r.dano_ao_castelo);
            }

            if (!modo_rapido && ie_contar_ativos(inimigos) > 0 && estado->vida_castelo > 0) {
                printf("[ENTER] Proximo turno | [r + ENTER] Simular resto da onda: ");
                int tecla = getchar();
                if (tecla == 'r' || tecla == 'R') {
                    modo_rapido = 1;
                    limparBuffer();
                } else if (tecla != '\n' && tecla != EOF) {
                    limparBuffer();
                }
            }
        }

        if (estado->vida_castelo > 0) {
            printf("\n>>> Fase %d concluida! Prepare suas defesas para a Fase %d. <<<\n",
                   estado->fase, estado->fase + 1);
            estado->fase++;
        }
    }

    // Mensagem de finalizando o jogo
    printf("\n==================== FIM DE JOGO ====================\n");
    printf("O castelo caiu na Fase %d! Pontuacao final: %d\n",
           estado->fase, estado->pontuacao);
    printf("=====================================================\n");

    liberarCaminho(&caminho);
}