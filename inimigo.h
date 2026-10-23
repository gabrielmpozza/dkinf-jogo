#ifndef INIMIGO_H
#define INIMIGO_H

#include "mapa.h"

// limite de inimigos por mapa: o vetor tem tamanho fixo,
// e um contador separado diz quantos estao em uso
#define MAX_INIMIGOS 20
#define VELOCIDADE_INIMIGO 2.0

// direcao em que o inimigo anda; inverte ao encontrar parede ou buraco
typedef enum
{
    ESQUERDA,
    DIREITA
} Direcao;

// dados de cada inimigo, conforme o enunciado: localizacao e direcao
typedef struct
{
    Posicao posicao;
    Direcao direcao;
} Inimigo;

void carregarInimigos(char mapa[LINHAS][COLUNAS], Inimigo inimigos[MAX_INIMIGOS], int *quantidade);
void desenharInimigos(Inimigo inimigos[MAX_INIMIGOS], int quantidade);
void moverInimigos(char mapa[LINHAS][COLUNAS], Inimigo inimigos[MAX_INIMIGOS], int quantidade);
bool colidiuComInimigo(Posicao posicaoJogador, Inimigo inimigos[MAX_INIMIGOS], int quantidade);

#endif