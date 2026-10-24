#ifndef INIMIGO_H
#define INIMIGO_H

#include "mapa.h"

// limite de inimigos por mapa: o vetor tem tamanho fixo,
// e um contador separado diz quantos estao em uso
#define MAX_INIMIGOS 20
// velocidade dos inimigos em passos (casas) por segundo;
// medida em tempo real, entao nao depende do FPS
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

// le os E do mapa para o vetor, troca cada E por espaco e conta quantos achou
// se houver mais E que MAX_INIMIGOS, ignora os extras e avisa no terminal
// quantidade por ponteiro: a funcao devolve quantos inimigos encontrou
void carregarInimigos(char mapa[LINHAS][COLUNAS], Inimigo inimigos[MAX_INIMIGOS], int *quantidade);
// desenha os inimigos por cima do mapa
void desenharInimigos(Inimigo inimigos[MAX_INIMIGOS], int quantidade);
// move cada inimigo uma casa na sua direcao; se nao puder, inverte a direcao
// vetor sem ponteiro: ja chega como endereco, entao as mudancas valem no original
void moverInimigos(char mapa[LINHAS][COLUNAS], Inimigo inimigos[MAX_INIMIGOS], int quantidade);
// retorna true se algum inimigo esta na mesma posicao do jogador
// recebe so a posicao, e nao o Jogador, para inimigo.h nao depender de jogador.h
bool colidiuComInimigo(Posicao posicaoJogador, Inimigo inimigos[MAX_INIMIGOS], int quantidade);

#endif