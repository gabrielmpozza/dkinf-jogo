#ifndef JOGADOR_H
#define JOGADOR_H

#include "mapa.h"

typedef struct
{
    Posicao posicao;
    float tempo;
    bool vivo;
} Jogador;

void desenharJogador(Jogador jogador);
void moverJogador(Jogador *jogador, char mapa[LINHAS][COLUNAS]);
bool chegouNaSaida(Jogador jogador, char mapa[LINHAS][COLUNAS]);

#endif