#include <stdio.h>
#include <stdlib.h>

#define COLUNAS 30
#define LINHAS 30

int main()
{

    FILE *file = fopen("mapa1.txt", "r");

    if (file == NULL)
    {
        printf("Erro: nao foi possivel abrir mapa1.txt\n");

        return EXIT_FAILURE;
    }

    printf("Arquivo aberto\n");

    char linha[COLUNAS + 3];
    int contador = 0;
    char mapa[LINHAS][COLUNAS] = {0};

    while (contador < LINHAS && fgets(linha, COLUNAS + 3, file) != NULL)
    {
        for (int c = 0; c < COLUNAS; c++)
        {
            mapa[contador][c] = linha[c];
        }
        contador++;
    }

    fclose(file);

    for (int l = 0; l < LINHAS; l++)
    {
        printf("%2d|", l);
        for (int c = 0; c < COLUNAS; c++)
        {
            printf("%c", mapa[l][c]);
        }
        printf("\n");
    }

    return EXIT_SUCCESS;
}