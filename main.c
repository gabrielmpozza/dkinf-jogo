/*
 * DKINF - donkey kong INF
 * trabalho final de algoritmos e programação (2026/2), UFRGS
 * Autor: Gabriel Machado Pozza
 *
 * jogo estilo donkey kong em C com raylib.
 */

#include <stdio.h>
#include <stdlib.h>
#include <raylib.h>
#include "jogador.h"
#include "inimigo.h"
#include "placar.h"

// fonte dos textos pequenos (HUD, opcoes, dicas): menor que o tile, cabe na linha 0
#define FONTE_FASE (TAMANHO_TILE - 5)
// fonte dos titulos (menu, pausa, fim, recorde, ranking): maior, para destacar
#define FONTE_MENSAGEM (TAMANHO_TILE * 2)

// quantidade de opcoes de cada menu (usada para a navegacao dar a volta)
#define OPCOES_MENU 3
#define OPCOES_PAUSA 3

// quadros por segundo do jogo
#define FPS 60

// tamanho do nome do arquivo de mapa ("mapa1.txt"), contando o '\0'
#define TAMANHO_NOME_MAPA 20

// layout do ranking: espaco entre as linhas e x de cada coluna (colunas medidas em tiles)
#define ESPACO_LINHA_RANKING (FONTE_FASE + 10)
#define COLUNA_POSICAO (5 * TAMANHO_TILE)
#define COLUNA_NOME (8 * TAMANHO_TILE)
#define COLUNA_TEMPO (21 * TAMANHO_TILE)

// telas do jogo (maquina de estado): cada uma tem sua atualizacao e seu desenho
typedef enum
{
    MENU,
    JOGANDO,
    PAUSA,
    FIM,
    DIGITAR_NOME,
    RANKING
} Estado;

bool reiniciarJogo(char mapa[LINHAS][COLUNAS], Jogador *jogador, Inimigo inimigos[MAX_INIMIGOS], int *quantidadeInimigos, float *acumuladorInimigos, const char *nomeMapa);
void navegarMenu(int *opcao, int quantidadeOpcoes);

int main()
{
    char mapa[LINHAS][COLUNAS] = {0};
    Jogador jogador;
    Inimigo inimigos[MAX_INIMIGOS];
    int quantidadeInimigos;
    float acumuladorInimigos = 0.0;
    int fase = 1;
    char nomeMapa[TAMANHO_NOME_MAPA];
    snprintf(nomeMapa, sizeof(nomeMapa), "mapa%d.txt", fase);
    Estado estado = MENU;
    // opcao destacada em cada menu (0 = primeira): cada menu guarda a sua
    int opcaoMenu = 0;
    int opcaoPausa = 0;
    bool sair = false;
    TIPO_PLACAR placar[MAX_PLACAR];
    // nome digitado na tela de recorde: ate TAMANHO_NOME - 1 letras + '\0'
    char nomeDigitado[TAMANHO_NOME] = "";
    int tamanhoNome = 0;
    int tecla = 0;

    carregarPlacar(placar);

    if (!reiniciarJogo(mapa, &jogador, inimigos, &quantidadeInimigos, &acumuladorInimigos, nomeMapa))
    {
        return EXIT_FAILURE;
    }

    // depuração: imprime a matriz no terminal para comparar com o arquivo
    for (int l = 0; l < LINHAS; l++)
    {
        printf("%2d|", l);
        for (int c = 0; c < COLUNAS; c++)
        {
            printf("%c", mapa[l][c]);
        }
        printf("\n");
    }

    InitWindow(LARGURA_JANELA, ALTURA_JANELA, "Donkey Kong");
    SetTargetFPS(FPS);
    // ESC nao fecha o jogo: a pausa eh no tab
    SetExitKey(KEY_NULL);

    // laco do jogo: cada volta e um quadro, redesenhado inteiro do zero
    while (!WindowShouldClose() && !sair)
    {
        // atualizacao: cada estado le o teclado e decide para onde ir
        switch (estado)
        {
        case MENU:

            navegarMenu(&opcaoMenu, OPCOES_MENU);

            if (IsKeyPressed(KEY_ENTER))
            {
                if (opcaoMenu == 0)
                {
                    fase = 1;
                    snprintf(nomeMapa, sizeof(nomeMapa), "mapa%d.txt", fase);
                    if (!reiniciarJogo(mapa, &jogador, inimigos, &quantidadeInimigos, &acumuladorInimigos, nomeMapa))
                    {
                        CloseWindow();
                        return EXIT_FAILURE;
                    }
                    estado = JOGANDO;
                }
                else if (opcaoMenu == 1)
                {
                    estado = RANKING;
                }
                else if (opcaoMenu == 2)
                {
                    sair = true;
                }
            }

            break;
        case JOGANDO:
            // o break sai do case antes de mover qualquer coisa: o jogo congela na pausa
            if (IsKeyPressed(KEY_TAB))
            {
                estado = PAUSA;
                opcaoPausa = 0;
                break;
            }

            // acumulador: soma o tempo real de cada quadro e move os inimigos
            // a cada (1 / VELOCIDADE_INIMIGO) segundos, independente do FPS
            acumuladorInimigos += GetFrameTime();

            if (acumuladorInimigos >= (1.0 / VELOCIDADE_INIMIGO))
            {
                moverInimigos(mapa, inimigos, quantidadeInimigos);
                acumuladorInimigos -= 1.0 / VELOCIDADE_INIMIGO;
            }

            // colisao verificada duas vezes: depois dos inimigos e depois do jogador;
            // com uma so, eles poderiam trocar de lugar sem nunca estar na mesma casa
            // morrer leva para a tela de game over (estado FIM)
            if (colidiuComInimigo(jogador.posicao, inimigos, quantidadeInimigos))
            {
                jogador.vivo = false;
                estado = FIM;
                break;
            }

            // a cada quadro: primeiro atualiza (teclado, movimento), depois desenha
            jogador.tempo += GetFrameTime();
            moverJogador(&jogador, mapa);

            if (colidiuComInimigo(jogador.posicao, inimigos, quantidadeInimigos))
            {
                jogador.vivo = false;
                estado = FIM;
                break;
            }

            // porta: carrega o proximo mapa; se nao existir, acabaram as fases e eh vitoria
            // o tempo eh guardado e devolvido para continuar contando entre as fases
            if (chegouNaSaida(jogador, mapa))
            {
                float tempoAtual = jogador.tempo;

                fase++;
                snprintf(nomeMapa, sizeof(nomeMapa), "mapa%d.txt", fase);
                if (mapaExiste(nomeMapa))
                {
                    // o mapa existe mas esta quebrado: eh o erro de quem fez o mapa, fecha o jogo
                    if (!reiniciarJogo(mapa, &jogador, inimigos, &quantidadeInimigos, &acumuladorInimigos, nomeMapa))
                    {
                        CloseWindow();
                        return EXIT_FAILURE;
                    }
                }
                else
                {
                    // nao existe o proximo mapa: acabaram as fases, eh vitoria (vivo continua true)
                    estado = FIM;
                    fase--;
                }

                jogador.tempo = tempoAtual;
            }
            break;
        case PAUSA:

            navegarMenu(&opcaoPausa, OPCOES_PAUSA);

            if (IsKeyPressed(KEY_ENTER))
            {
                if (opcaoPausa == 0)
                {
                    estado = JOGANDO;
                }
                else if (opcaoPausa == 1)
                {
                    estado = MENU;
                }
                else if (opcaoPausa == 2)
                {
                    sair = true;
                }
            }

            break;
        case FIM:
            if (IsKeyPressed(KEY_ENTER))
            {
                // so vitoria concorre ao ranking, e so se o tempo entra no top 10
                if (jogador.vivo)
                {
                    if (posicaoNoPlacar(placar, jogador.tempo) != -1)
                    {
                        nomeDigitado[0] = '\0';
                        tamanhoNome = 0;
                        estado = DIGITAR_NOME;
                    }
                    else
                    {
                        estado = MENU;
                    }
                }
                else
                {
                    estado = MENU;
                }
            }
            break;
        case DIGITAR_NOME:

            // letra digitada neste quadro, ou o 0 se nenhuma; nao espera o jogador
            tecla = GetCharPressed();

            if (tecla != 0 && tamanhoNome < TAMANHO_NOME - 1)
            {
                nomeDigitado[tamanhoNome] = tecla;
                tamanhoNome++;
                nomeDigitado[tamanhoNome] = '\0';
            }

            if (IsKeyPressed(KEY_BACKSPACE) && tamanhoNome > 0)
            {
                tamanhoNome--;
                nomeDigitado[tamanhoNome] = '\0';
            }

            if (IsKeyPressed(KEY_ENTER) && tamanhoNome > 0)
            {
                int posicao = posicaoNoPlacar(placar, jogador.tempo);
                inserirNoPlacar(placar, posicao, nomeDigitado, jogador.tempo);
                salvarPlacar(placar);
                estado = RANKING;
            }

            break;
        case RANKING:
            if (IsKeyPressed(KEY_ENTER))
            {
                estado = MENU;
            }
            break;
        }

        BeginDrawing();

        // a ordem das chamadas eh a ordem das camadas: fundo, mapa, jogador, texto
        ClearBackground(BLACK);

        // desenho: cada estado desenha a sua tela
        switch (estado)
        {
        case MENU:
            DrawText("Donkey Kong", (LARGURA_JANELA - MeasureText("Donkey Kong", FONTE_MENSAGEM)) / 2, ALTURA_JANELA / 4, FONTE_MENSAGEM, GOLD);
            // opcao selecionada em dourado, as outras em branco
            DrawText("Novo jogo", (LARGURA_JANELA - MeasureText("Novo jogo", FONTE_FASE)) / 2, ALTURA_JANELA / 2, FONTE_FASE, opcaoMenu == 0 ? GOLD : WHITE);
            DrawText("Ranking", (LARGURA_JANELA - MeasureText("Ranking", FONTE_FASE)) / 2, ALTURA_JANELA / 2 + 2 * FONTE_FASE, FONTE_FASE, opcaoMenu == 1 ? GOLD : WHITE);
            DrawText("Sair", (LARGURA_JANELA - MeasureText("Sair", FONTE_FASE)) / 2, ALTURA_JANELA / 2 + 4 * FONTE_FASE, FONTE_FASE, opcaoMenu == 2 ? GOLD : WHITE);
            break;
        case JOGANDO:
            desenharMapa(mapa);
            desenharJogador(jogador);
            desenharInimigos(inimigos, quantidadeInimigos);

            // y centraliza o texto na altura da linha 0, qualquer que seja a fonte
            DrawText(TextFormat("Fase %d", fase), 5, (TAMANHO_TILE - FONTE_FASE) / 2, FONTE_FASE, WHITE);
            DrawText(TextFormat("Tempo: %.2f", jogador.tempo), LARGURA_JANELA / 2, (TAMANHO_TILE - FONTE_FASE) / 2, FONTE_FASE, WHITE);

            break;
        case PAUSA:
            DrawText("Pausado", (LARGURA_JANELA - MeasureText("Pausado", FONTE_MENSAGEM)) / 2, ALTURA_JANELA / 4, FONTE_MENSAGEM, GOLD);
            DrawText("Continuar", (LARGURA_JANELA - MeasureText("Continuar", FONTE_FASE)) / 2, ALTURA_JANELA / 2, FONTE_FASE, opcaoPausa == 0 ? GOLD : WHITE);
            DrawText("Voltar ao menu", (LARGURA_JANELA - MeasureText("Voltar ao menu", FONTE_FASE)) / 2, ALTURA_JANELA / 2 + 2 * FONTE_FASE, FONTE_FASE, opcaoPausa == 1 ? GOLD : WHITE);
            DrawText("Sair", (LARGURA_JANELA - MeasureText("Sair", FONTE_FASE)) / 2, ALTURA_JANELA / 2 + 4 * FONTE_FASE, FONTE_FASE, opcaoPausa == 2 ? GOLD : WHITE);
            break;
        case FIM:
            if (jogador.vivo)
            {
                DrawText("Vitoria", (LARGURA_JANELA - MeasureText("Vitoria", FONTE_MENSAGEM)) / 2, ALTURA_JANELA / 4, FONTE_MENSAGEM, GOLD);
            }
            else
            {
                DrawText("Game over", (LARGURA_JANELA - MeasureText("Game over", FONTE_MENSAGEM)) / 2, ALTURA_JANELA / 4, FONTE_MENSAGEM, RED);
            }

            DrawText(TextFormat("Tempo: %.2f", jogador.tempo),
                     (LARGURA_JANELA - MeasureText(TextFormat("Tempo: %.2f", jogador.tempo), FONTE_FASE)) / 2,
                     ALTURA_JANELA / 2, FONTE_FASE, WHITE);

            DrawText("Enter para continuar",
                     (LARGURA_JANELA - MeasureText("Enter para continuar", FONTE_FASE)) / 2,
                     ALTURA_JANELA / 2 + 4 * FONTE_FASE, FONTE_FASE, GRAY);

            break;
        case DIGITAR_NOME:
            DrawText("Novo recorde!", (LARGURA_JANELA - MeasureText("Novo recorde!", FONTE_MENSAGEM)) / 2, ALTURA_JANELA / 4, FONTE_MENSAGEM, GOLD);
            DrawText("Digite seu nome:", (LARGURA_JANELA - MeasureText("Digite seu nome:", FONTE_FASE)) / 2, ALTURA_JANELA / 2, FONTE_FASE, WHITE);
            DrawText(nomeDigitado, (LARGURA_JANELA - MeasureText(nomeDigitado, FONTE_FASE)) / 2, ALTURA_JANELA / 2 + 2 * FONTE_FASE, FONTE_FASE, GOLD);
            DrawText("Enter para confirmar", (LARGURA_JANELA - MeasureText("Enter para confirmar", FONTE_FASE)) / 2, ALTURA_JANELA / 2 + 4 * FONTE_FASE, FONTE_FASE, GRAY);
            break;
        case RANKING:
            DrawText("Ranking", (LARGURA_JANELA - MeasureText("Ranking", FONTE_MENSAGEM)) / 2, ALTURA_JANELA / 8, FONTE_MENSAGEM, GOLD);

            // posicoes vazias (tempo == TEMPO_VAZIO) nao sao desenhadas
            for (int i = 0; i < MAX_PLACAR; i++)
            {
                if (placar[i].tempo != TEMPO_VAZIO)
                {
                    int y = ALTURA_JANELA / 4 + i * ESPACO_LINHA_RANKING;

                    DrawText(TextFormat("%d.", i + 1), COLUNA_POSICAO, y, FONTE_FASE, WHITE);
                    DrawText(placar[i].nome, COLUNA_NOME, y, FONTE_FASE, WHITE);
                    DrawText(TextFormat("%.2f", placar[i].tempo), COLUNA_TEMPO, y, FONTE_FASE, WHITE);
                }
            }

            if (placar[0].tempo == TEMPO_VAZIO)
            {
                DrawText("Nenhum recorde ainda", (LARGURA_JANELA - MeasureText("Nenhum recorde ainda", FONTE_FASE)) / 2, ALTURA_JANELA / 2, FONTE_FASE, WHITE);
            }

            DrawText("Enter para voltar ao menu", (LARGURA_JANELA - MeasureText("Enter para voltar ao menu", FONTE_FASE)) / 2, ALTURA_JANELA - 4 * FONTE_FASE, FONTE_FASE, GRAY);
            break;
        }

        EndDrawing();
    }

    CloseWindow();

    return EXIT_SUCCESS;
}

// deixa o jogo no estado inicial da fase indicada: recarrega o mapa e os inimigos,
// zera o tempo e o acumulador; usada no novo jogo e na troca de fase
bool reiniciarJogo(char mapa[LINHAS][COLUNAS], Jogador *jogador, Inimigo inimigos[MAX_INIMIGOS], int *quantidadeInimigos, float *acumuladorInimigos, const char *nomeMapa)
{
    if (!carregarMapa(mapa, nomeMapa, &jogador->posicao))
    {
        return false;
    }

    carregarInimigos(mapa, inimigos, quantidadeInimigos);

    jogador->tempo = 0.0;
    jogador->vivo = true;
    *acumuladorInimigos = 0.0;

    return true;
}

// setas mudam a opcao destacada; passando do fim volta ao comeco e vice-versa
void navegarMenu(int *opcao, int quantidadeOpcoes)
{
    if (IsKeyPressed(KEY_DOWN))
    {
        (*opcao)++;
        if (*opcao > (quantidadeOpcoes - 1))
        {
            *opcao = 0;
        }
    }
    else if (IsKeyPressed(KEY_UP))
    {
        (*opcao)--;
        if (*opcao < 0)
        {
            *opcao = (quantidadeOpcoes - 1);
        }
    }
}
