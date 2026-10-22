#include "inimigo.h"
#include <stdio.h>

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