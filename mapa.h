#ifndef MAPA_H
#define MAPA_H

#include <stdbool.h>

// dimensoes fixas do mapa, definidas pelo enunciado (30x30)
#define COLUNAS 30
#define LINHAS 30

// lado de cada quadrado do mapa, em pixels
// todo o resto do tamanho da tela eh calculado a partir dele
#define TAMANHO_TILE 25

// a janela tem exatamente o tamanho do mapa: x = colunas, y = linhas
#define LARGURA_JANELA (TAMANHO_TILE * COLUNAS)
#define ALTURA_JANELA (TAMANHO_TILE * LINHAS)

// posicao (linha, coluna) de algo no mapa: usada pelo jogador e pelos inimigos
// fica aqui e nao em jogador.h para a dependencia ser num sentido so:
// jogador.h inclui mapa.h, nunca o contrario (evita inclusao circular)
typedef struct
{
    int linha;
    int coluna;
} Posicao;

// le o arquivo de mapa para a matriz e grava onde esta o P
// retorna false se o arquivo nao abrir, nao tiver exatamente um P ou nao tiver F
bool carregarMapa(char mapa[LINHAS][COLUNAS], const char *nome, Posicao *inicioJogador);
// desenha o mapa, um quadrado colorido por caractere
void desenharMapa(char mapa[LINHAS][COLUNAS]);
// retorna true se o arquivo de mapa existe (consegue abrir para leitura)
bool mapaExiste(const char *nome);

#endif