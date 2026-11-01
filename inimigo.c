#include <stdio.h>
#include <raylib.h>
#include "inimigo.h"

// procura os 'E' no mapa e guarda cada um no vetor, comecando para a direita;
// o 'E' vira espaco: a partir daqui o inimigo vive no vetor, nao na matriz
void carregarInimigos(char mapa[LINHAS][COLUNAS], Inimigo inimigos[MAX_INIMIGOS], int *quantidade)
{
    *quantidade = 0;
    int ignorados = 0;

    for (int l = 0; l < LINHAS; l++)
    {
        for (int c = 0; c < COLUNAS; c++)
        {
            if (mapa[l][c] == 'E')
            {
                if (*quantidade < MAX_INIMIGOS)
                {
                    inimigos[*quantidade].posicao.linha = l;
                    inimigos[*quantidade].posicao.coluna = c;
                    inimigos[*quantidade].direcao = DIREITA;
                    (*quantidade)++;
                }
                else
                {
                    // vetor cheio: o inimigo extra eh ignorado, sem escrever fora do vetor
                    ignorados++;
                }
                mapa[l][c] = ' ';
            }
        }
    }

    if (ignorados != 0)
    {
        printf("Aviso: %d inimigos ignorados (maximo: %d)\n", ignorados, MAX_INIMIGOS);
    }
}

void desenharInimigos(Inimigo inimigos[MAX_INIMIGOS], int quantidade)
{
    for (int i = 0; i < quantidade; i++)
    {
        DrawRectangle(inimigos[i].posicao.coluna * TAMANHO_TILE, inimigos[i].posicao.linha * TAMANHO_TILE, TAMANHO_TILE, TAMANHO_TILE, ORANGE);
    }
}

// mesmas regras do jogador: dentro da matriz, nao eh parede e tem chao embaixo
void moverInimigos(char mapa[LINHAS][COLUNAS], Inimigo inimigos[MAX_INIMIGOS], int quantidade)
{
    for (int i = 0; i < quantidade; i++)
    {
        int destino = inimigos[i].posicao.coluna;

        if (inimigos[i].direcao == DIREITA)
        {
            destino++;
        }
        else
        {
            destino--;
        }

        if (destino >= 0 &&
            destino < COLUNAS &&
            inimigos[i].posicao.linha + 1 < LINHAS &&
            mapa[inimigos[i].posicao.linha][destino] != 'Z' &&
            (mapa[inimigos[i].posicao.linha + 1][destino] == 'Z' || mapa[inimigos[i].posicao.linha + 1][destino] == 'H'))
        {
            inimigos[i].posicao.coluna = destino;
        }
        else
        {
            // bateu na parede, borda ou buraco: vira e anda para o outro lado no proximo passo
            if (inimigos[i].direcao == DIREITA)
            {
                inimigos[i].direcao = ESQUERDA;
            }
            else
            {
                inimigos[i].direcao = DIREITA;
            }
        }
    }
}

bool colidiuComInimigo(Posicao posicaoJogador, Inimigo inimigos[MAX_INIMIGOS], int quantidade)
{
    for (int i = 0; i < quantidade; i++)
    {
        if ((posicaoJogador.coluna == inimigos[i].posicao.coluna) && (posicaoJogador.linha == inimigos[i].posicao.linha))
        {
            return true;
        }
    }

    return false;
}