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

    if ((IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) && mapa[jogador->posicao.linha][jogador->posicao.coluna] == 'S')
    {
        int linhaBusca = jogador->posicao.linha - 1;
        while (linhaBusca >= 0 && mapa[linhaBusca][jogador->posicao.coluna] != 'D')
        {
            linhaBusca--;
        }

        if (linhaBusca >= 0)
        {
            jogador->posicao.linha = linhaBusca;
        }
    }

    if ((IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) && mapa[jogador->posicao.linha][jogador->posicao.coluna] == 'D')
    {
        int linhaBusca = jogador->posicao.linha + 1;
        while (linhaBusca < LINHAS && mapa[linhaBusca][jogador->posicao.coluna] != 'S')
        {
            linhaBusca++;
        }

        if (linhaBusca < LINHAS)
        {
            jogador->posicao.linha = linhaBusca;
        }
    }

    if (destino >= 0 &&
        destino < COLUNAS &&
        jogador->posicao.linha + 1 < LINHAS &&
        mapa[jogador->posicao.linha][destino] != 'Z' &&
        (mapa[jogador->posicao.linha + 1][destino] == 'Z' || mapa[jogador->posicao.linha + 1][destino] == 'H'))
    {
        jogador->posicao.coluna = destino;
    }
}

bool chegouNaSaida(Jogador jogador, char mapa[LINHAS][COLUNAS])
{
    return mapa[jogador.posicao.linha][jogador.posicao.coluna] == 'F';
}