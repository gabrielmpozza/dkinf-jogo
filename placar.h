#ifndef PLACAR_H
#define PLACAR_H

#include <float.h>

#define TEMPO_VAZIO DBL_MAX
#define MAX_PLACAR 10

typedef struct tipo_placar
{
    char nome[20];
    int time;
    double tempo;
    double pontuacao;
} TIPO_PLACAR;

void carregarPlacar(TIPO_PLACAR placar[MAX_PLACAR]);
void salvarPlacar(TIPO_PLACAR placar[MAX_PLACAR]);
int posicaoNoPlacar(TIPO_PLACAR placar[MAX_PLACAR], double tempoNovo);
void inserirNoPlacar(TIPO_PLACAR placar[MAX_PLACAR], int posicao, const char *nome, double tempo);

#endif