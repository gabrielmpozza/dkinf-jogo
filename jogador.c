#include <raylib.h>
#include "jogador.h"

void desenharJogador(Jogador jogador)
{
    DrawRectangle(jogador.posicao.coluna * TAMANHO_TILE, jogador.posicao.linha * TAMANHO_TILE, TAMANHO_TILE, TAMANHO_TILE, GREEN);
}

// le o teclado e move o jogador: horizontal, subida e descida de escada
void moverJogador(Jogador *jogador, char mapa[LINHAS][COLUNAS])
{
    // movimento horizontal: calcula o destino, valida e so entao move
    int destino = jogador->posicao.coluna;

    if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D))
    {
        destino++;
    }
    else if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A))
    {
        destino--;
    }

    // regras: destino dentro da matriz, destino nao eh plataforma,
    // e existe chao embaixo (linha + 1 dentro da matriz e com Z ou H)
    // H tambem conta como chao: o D do topo da escada fica em cima de um H,
    // e sem isso o jogador nao conseguiria voltar para o D e descer
    if (destino >= 0 &&
        destino < COLUNAS &&
        jogador->posicao.linha + 1 < LINHAS &&
        mapa[jogador->posicao.linha][destino] != 'Z' &&
        (mapa[jogador->posicao.linha + 1][destino] == 'Z' || mapa[jogador->posicao.linha + 1][destino] == 'H'))
    {
        jogador->posicao.coluna = destino;
    }

    // subida: em cima de um S, sobe ate o primeiro D acima na mesma coluna
    // o while para ao achar o D ou ao passar da linha 0; se passou, nao existe D e nao move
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

    // descida: em cima de um D, desce ate o primeiro S abaixo na mesma coluna
    // o while para ao achar o S ou ao passar da ultima linha; se passou, nao move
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
}

bool chegouNaSaida(Jogador jogador, char mapa[LINHAS][COLUNAS])
{
    return mapa[jogador.posicao.linha][jogador.posicao.coluna] == 'F';
}