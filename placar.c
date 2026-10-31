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

int posicaoNoPlacar(TIPO_PLACAR placar[MAX_PLACAR], double tempoNovo)
{

    for (int i = 0; i < MAX_PLACAR; i++)
    {
        if (tempoNovo < placar[i].tempo)
        {
            return i;
        }
    }

    return -1;
}

void inserirNoPlacar(TIPO_PLACAR placar[MAX_PLACAR], int posicao, const char *nome, double tempo)
{

    if (posicao < 0 || posicao >= MAX_PLACAR)
    {
        return;
    }

    for (int i = MAX_PLACAR - 1; i > posicao; i--)
    {
        placar[i] = placar[i - 1];
    }

    snprintf(placar[posicao].nome, sizeof(placar[posicao].nome), "%s", nome);
    placar[posicao].time = 0;
    placar[posicao].tempo = tempo;
    placar[posicao].pontuacao = 0.0;
}