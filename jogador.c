#include <raylib.h>
#include "jogador.h"

void desenharJogador(Jogador jogador)
{
    DrawRectangle(jogador.posicao.coluna * TAMANHO_TILE, jogador.posicao.linha * TAMANHO_TILE, TAMANHO_TILE, TAMANHO_TILE, GREEN);
}

void moverJogador(Jogador *jogador, char mapa[LINHAS][COLUNAS])
{
    if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D))
    {
        jogador->posicao.coluna++;
    }
    else if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A))
    {
        jogador->posicao.coluna--;
    }
}