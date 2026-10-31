#include "placar.h"
#include <stdio.h>

void carregarPlacar(TIPO_PLACAR placar[MAX_PLACAR])
{
    for (int i = 0; i < MAX_PLACAR; i++)
    {
        placar[i].nome[0] = '\0';
        placar[i].time = 0;
        placar[i].tempo = TEMPO_VAZIO;
        placar[i].pontuacao = 0.0;
    }

    FILE *arquivo = fopen("placar.bin", "rb");

    if (arquivo == NULL)
    {
        return;
    }

    fread(placar, sizeof(TIPO_PLACAR), MAX_PLACAR, arquivo);

    fclose(arquivo);
}

void salvarPlacar(TIPO_PLACAR placar[MAX_PLACAR])
{

    FILE *arquivo = fopen("placar.bin", "wb");

    if (arquivo == NULL)
    {
        printf("Erro: nao foi possivel salvar o placar.bin\n");
        return;
    }

    fwrite(placar, sizeof(TIPO_PLACAR), MAX_PLACAR, arquivo);

    fclose(arquivo);
}