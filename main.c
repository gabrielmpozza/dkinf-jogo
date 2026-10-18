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

int main()
{
    char mapa[LINHAS][COLUNAS] = {0};
    Jogador jogador;

    // a funcao ja imprime a mensagem de erro: aqui so encerra
    if (!carregarMapa(mapa, "mapa1.txt", &jogador.posicao))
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
        moverJogador(&jogador, mapa);
        BeginDrawing();

        // a ordem das chamadas eh a ordem das camadas: fundo, mapa, jogador, texto
        ClearBackground(BLACK);
        desenharMapa(mapa);
        desenharJogador(jogador);

        // y centraliza o texto na altura da linha 0, qualquer que seja a fonte
        DrawText("Fase 1", 5, (TAMANHO_TILE - FONTE_FASE) / 2, FONTE_FASE, WHITE);

        EndDrawing();
    }

    CloseWindow();

    return EXIT_SUCCESS;
}
