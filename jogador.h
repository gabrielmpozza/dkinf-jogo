#ifndef JOGADOR_H
#define JOGADOR_H

#include "mapa.h"

// dados do jogador, conforme o enunciado: localizacao, tempo e estado
typedef struct
{
    Posicao posicao;
    float tempo;
    bool vivo;
} Jogador;

// desenha o jogador por cima do mapa
// por valor: so le a posicao, nao altera o jogador
void desenharJogador(Jogador jogador);

// le o teclado e move o jogador se o movimento for valido
// por ponteiro: precisa alterar a posicao do jogador original
void moverJogador(Jogador *jogador, char mapa[LINHAS][COLUNAS]);

// retorna true se o jogador esta em cima da porta de saida (F)
// por valor: so le a posicao
bool chegouNaSaida(Jogador jogador, char mapa[LINHAS][COLUNAS]);

#endif