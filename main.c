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

// fonte do "fase 1": menor que o tile, para caber na linha 0 do mapa
#define FONTE_FASE (TAMANHO_TILE - 5)
#define FONTE_MENSAGEM (TAMANHO_TILE * 2)
#define MARGEM_MENSAGEM (TAMANHO_TILE / 2)

int main()
{
    char mapa[LINHAS][COLUNAS] = {0};
    Jogador jogador;
    bool faseConcluida = false;

    // a funcao ja imprime a mensagem de erro: aqui so encerra
    if (!carregarMapa(mapa, "mapa1.txt", &jogador.posicao))
    {
        return EXIT_FAILURE;
    }

    jogador.tempo = 0.0;
    jogador.vivo = true;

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
            moverJogador(&jogador, mapa);
        }

        if (chegouNaSaida(jogador, mapa))
        {
            faseConcluida = true;
        }

        BeginDrawing();

        // a ordem das chamadas eh a ordem das camadas: fundo, mapa, jogador, texto
        ClearBackground(BLACK);
        desenharMapa(mapa);
        desenharJogador(jogador);

        // y centraliza o texto na altura da linha 0, qualquer que seja a fonte
        DrawText("Fase 1", 5, (TAMANHO_TILE - FONTE_FASE) / 2, FONTE_FASE, WHITE);

        if (faseConcluida)
        {
            int largura = MeasureText("Fase concluida", FONTE_MENSAGEM);
            int x = (LARGURA_JANELA - largura) / 2;
            int y = (ALTURA_JANELA - FONTE_MENSAGEM) / 2;
            DrawRectangle(x - MARGEM_MENSAGEM, y - MARGEM_MENSAGEM, largura + 2 * MARGEM_MENSAGEM, FONTE_MENSAGEM + 2 * MARGEM_MENSAGEM, WHITE);
            DrawText("Fase concluida", x, y, FONTE_MENSAGEM, GOLD);
        }

        EndDrawing();
    }

    CloseWindow();

    return EXIT_SUCCESS;
}
