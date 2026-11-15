#ifndef PLACAR_H
#define PLACAR_H

#include <float.h>

// marca posicao vazia: o maior double possivel, entao qualquer tempo real eh melhor
#define TEMPO_VAZIO DBL_MAX
// o ranking guarda so os 10 melhores tempos
#define MAX_PLACAR 10

// tamanho do nome no placar, contando o '\0': cabem TAMANHO_NOME - 1 letras
#define TAMANHO_NOME 20

// registro do placar exatamente como no enunciado; gravado assim no placar.bin
typedef struct tipo_placar
{
    char nome[TAMANHO_NOME];
    int time;
    double tempo;
    double pontuacao;
} TIPO_PLACAR;

// le o placar.bin para o vetor; sem arquivo, o vetor fica todo vazio
void carregarPlacar(TIPO_PLACAR placar[MAX_PLACAR]);
// grava o vetor inteiro no placar.bin
void salvarPlacar(TIPO_PLACAR placar[MAX_PLACAR]);
// retorna a posicao (0 a MAX_PLACAR - 1) onde o tempo entraria, ou -1 se nao entra no top 10
int posicaoNoPlacar(TIPO_PLACAR placar[MAX_PLACAR], double tempoNovo);
// insere nome e tempo na posicao, empurrando os de baixo; o ultimo sai
void inserirNoPlacar(TIPO_PLACAR placar[MAX_PLACAR], int posicao, const char *nome, double tempo);

#endif