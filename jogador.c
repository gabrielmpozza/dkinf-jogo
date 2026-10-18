#include <raylib.h>
#include "jogador.h"

void desenharJogador(Jogador jogador)
{
    DrawRectangle(jogador.posicao.coluna * TAMANHO_TILE, jogador.posicao.linha * TAMANHO_TILE, TAMANHO_TILE, TAMANHO_TILE, GREEN);
}

void moverJogador(Jogador *jogador, char mapa[LINHAS][COLUNAS])
{
    int destino;

    if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D))
    {
        destino = jogador->posicao.coluna + 1;
        if (destino >= 0 && destino < COLUNAS)
        {
            jogador->posicao.coluna = destino;
        }
    }
    else if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A))
    {
        destino = jogador->posicao.coluna - 1;
        if (destino >= 0 && destino < COLUNAS)
        {
            jogador->posicao.coluna = destino;
        }
    }
}