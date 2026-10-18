#include <raylib.h>
#include "jogador.h"

void desenharJogador(Jogador jogador)
{
    DrawRectangle(jogador.posicao.coluna * TAMANHO_TILE, jogador.posicao.linha * TAMANHO_TILE, TAMANHO_TILE, TAMANHO_TILE, GREEN);
}

void moverJogador(Jogador *jogador, char mapa[LINHAS][COLUNAS])
{
    int destino = jogador->posicao.coluna;

    if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D))
    {
        destino++;
    }
    else if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A))
    {
        destino--;
    }

    if (destino >= 0 && destino < COLUNAS && mapa[jogador->posicao.linha][destino] != 'Z')
    {
        jogador->posicao.coluna = destino;
    }
}