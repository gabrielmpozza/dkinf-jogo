#include <raylib.h>
#include "jogador.h"

void desenharJogador(Jogador jogador)
{
    DrawRectangle(jogador.posicao.coluna * TAMANHO_TILE, jogador.posicao.linha * TAMANHO_TILE, TAMANHO_TILE, TAMANHO_TILE, GREEN);
}