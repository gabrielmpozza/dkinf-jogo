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

#endif