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

// fonte do "fase 1": menor que o tile, para caber na linha 0 do mapa
#define FONTE_FASE (TAMANHO_TILE - 5)
// fonte da mensagem de Venceu: maior, para destacar no centro da tela
#define FONTE_MENSAGEM (TAMANHO_TILE * 2)
// espaco entre o texto da mensagem e a borda do quadro branco
#define MARGEM_MENSAGEM (TAMANHO_TILE / 2)

bool reiniciarJogo(char mapa[LINHAS][COLUNAS], Jogador *jogador, bool *faseConcluida, Inimigo inimigos[MAX_INIMIGOS], int *quantidadeInimigos, float *acumuladorInimigos, const char *nomeMapa);

int main()
{
    char mapa[LINHAS][COLUNAS] = {0};
    Jogador jogador;
    bool faseConcluida = false; // ao chegar na porta, trava o movimento
    Inimigo inimigos[MAX_INIMIGOS];
    int quantidadeInimigos;
    float acumuladorInimigos = 0.0;
    int fase = 1;
    char nomeMapa[20];
    snprintf(nomeMapa, sizeof(nomeMapa), "mapa%d.txt", fase);

    if (!reiniciarJogo(mapa, &jogador, &faseConcluida, inimigos, &quantidadeInimigos, &acumuladorInimigos, nomeMapa))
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
    SetTargetFPS(60);

    // laco do jogo: cada volta e um quadro, redesenhado inteiro do zero
    while (!WindowShouldClose())
    {
        if (!faseConcluida)
        {
            acumuladorInimigos += GetFrameTime();

            if (acumuladorInimigos >= (1.0 / VELOCIDADE_INIMIGO))
            {
                moverInimigos(mapa, inimigos, quantidadeInimigos);
                acumuladorInimigos -= 1.0 / VELOCIDADE_INIMIGO;
            }

            if (colidiuComInimigo(jogador.posicao, inimigos, quantidadeInimigos))
            {
                fase = 1;
                snprintf(nomeMapa, sizeof(nomeMapa), "mapa%d.txt", fase);
                if (!reiniciarJogo(mapa, &jogador, &faseConcluida, inimigos, &quantidadeInimigos, &acumuladorInimigos, nomeMapa))
                {
                    CloseWindow();
                    return EXIT_FAILURE;
                }
            }

            // a cada quadro: primeiro atualiza (teclado, movimento), depois desenha
            if (!faseConcluida)
            {
                jogador.tempo += GetFrameTime();
                moverJogador(&jogador, mapa);
            }

            if (!faseConcluida && chegouNaSaida(jogador, mapa))
            {
                float tempoAtual = jogador.tempo;

                fase++;
                snprintf(nomeMapa, sizeof(nomeMapa), "mapa%d.txt", fase);
                if (!reiniciarJogo(mapa, &jogador, &faseConcluida, inimigos, &quantidadeInimigos, &acumuladorInimigos, nomeMapa))
                {
                    faseConcluida = true;
                    fase--;
                }
                jogador.tempo = tempoAtual;
            }

            if (colidiuComInimigo(jogador.posicao, inimigos, quantidadeInimigos))
            {
                fase = 1;
                snprintf(nomeMapa, sizeof(nomeMapa), "mapa%d.txt", fase);
                if (!reiniciarJogo(mapa, &jogador, &faseConcluida, inimigos, &quantidadeInimigos, &acumuladorInimigos, nomeMapa))
                {
                    CloseWindow();
                    return EXIT_FAILURE;
                }
            }
        }

        BeginDrawing();

        // a ordem das chamadas eh a ordem das camadas: fundo, mapa, jogador, texto
        ClearBackground(BLACK);
        desenharMapa(mapa);
        desenharJogador(jogador);
        desenharInimigos(inimigos, quantidadeInimigos);

        // y centraliza o texto na altura da linha 0, qualquer que seja a fonte
        DrawText(TextFormat("Fase %d", fase), 5, (TAMANHO_TILE - FONTE_FASE) / 2, FONTE_FASE, WHITE);
        DrawText(TextFormat("Tempo: %.2f", jogador.tempo), LARGURA_JANELA / 2, (TAMANHO_TILE - FONTE_FASE) / 2, FONTE_FASE, WHITE);

        if (faseConcluida)
        {
            // centraliza: posicao = (espaco da janela - tamanho do texto) / 2
            // o quadro branco fica uma margem maior que o texto em cada lado
            int largura = MeasureText("Venceu", FONTE_MENSAGEM);
            int x = (LARGURA_JANELA - largura) / 2;
            int y = (ALTURA_JANELA - FONTE_MENSAGEM) / 2;
            DrawRectangle(x - MARGEM_MENSAGEM, y - MARGEM_MENSAGEM, largura + 2 * MARGEM_MENSAGEM, FONTE_MENSAGEM + 2 * MARGEM_MENSAGEM, WHITE);
            DrawText("Venceu", x, y, FONTE_MENSAGEM, GOLD);
        }

        EndDrawing();
    }

    CloseWindow();

    return EXIT_SUCCESS;
}

bool reiniciarJogo(char mapa[LINHAS][COLUNAS], Jogador *jogador, bool *faseConcluida, Inimigo inimigos[MAX_INIMIGOS], int *quantidadeInimigos, float *acumuladorInimigos, const char *nomeMapa)
{
    if (!carregarMapa(mapa, nomeMapa, &jogador->posicao))
    {
        return false;
    }

    carregarInimigos(mapa, inimigos, quantidadeInimigos);

    jogador->tempo = 0.0;
    jogador->vivo = true;
    *faseConcluida = false;
    *acumuladorInimigos = 0.0;

    return true;
}
