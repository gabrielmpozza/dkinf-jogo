#include "placar.h"
#include <stdio.h>

void carregarPlacar(TIPO_PLACAR placar[MAX_PLACAR])
{
    // comeca tudo vazio; se o arquivo nao existir, o ranking simplesmente fica vazio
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
        // sem arquivo nao eh erro: eh a primeira vez que o jogo roda
        return;
    }

    // le os 10 registros de uma vez, do jeito que foram gravados
    fread(placar, sizeof(TIPO_PLACAR), MAX_PLACAR, arquivo);

    fclose(arquivo);
}

void salvarPlacar(TIPO_PLACAR placar[MAX_PLACAR])
{

    // "wb" apaga o arquivo antigo e grava o vetor inteiro de novo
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

    // primeira posicao com tempo maior (pior) que o novo; vazio vale TEMPO_VAZIO e sempre perde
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

    // posicao invalida: nao escreve fora do vetor
    if (posicao < 0 || posicao >= MAX_PLACAR)
    {
        return;
    }

    // de baixo para cima: cada um desce uma posicao, e o ultimo cai fora
    for (int i = MAX_PLACAR - 1; i > posicao; i--)
    {
        placar[i] = placar[i - 1];
    }

    // "%s" com sizeof: copia o nome sem passar dos 20 bytes
    snprintf(placar[posicao].nome, sizeof(placar[posicao].nome), "%s", nome);
    // time e pontuacao fazem parte do TIPO_PLACAR do enunciado, mas o jogo nao usa
    placar[posicao].time = 0;
    placar[posicao].tempo = tempo;
    placar[posicao].pontuacao = 0.0;
}