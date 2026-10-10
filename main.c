/*
 * DKINF - donkey kong INF
 * trabalho final de algoritmos e programação (2026/2), UFRGS
 * Autor: Gabriel Machado Pozza
 *
 * semana 1: le o mapa de um arquivo texto e desenha na janela da raylib,
 * cada caractere virando um quadrado colorido.
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <raylib.h>

// dimensoes fixas do mapa, definidas pelo enunciado (30x30)
#define COLUNAS 30
#define LINHAS 30

// lado de cada quadrado do mapa, em pixels
// todo o resto do tamanho da tela eh calculado a partir dele
#define TAMANHO_TILE 25

// a janela tem exatamente o tamanho do mapa: x = colunas, y = linhas
#define LARGURA_JANELA (TAMANHO_TILE * COLUNAS)
#define ALTURA_JANELA (TAMANHO_TILE * LINHAS)

// fonte do "fase 1": menor que o tile, para caber na linha 0 do mapa
#define FONTE_FASE (TAMANHO_TILE - 5)

bool carregarMapa(char mapa[LINHAS][COLUNAS], const char *nome);
void desenharMapa(char mapa[LINHAS][COLUNAS]);

int main()
{
    char mapa[LINHAS][COLUNAS] = {0};

    // a funcao ja imprime a mensagem de erro: aqui so encerra
    if (!carregarMapa(mapa, "mapa1.txt"))
    {
        return EXIT_FAILURE;
    }

    // depuração: imprime a matriz no terminal para comparar com o arquivo
    for (int l = 0; l < LINHAS; l++)
    {
        printf("%2d|", l);
        for (int c = 0; c < COLUNAS; c++)
        {
            printf("%c", mapa[l][c]);
        }
        printf("\n");
    }

    InitWindow(LARGURA_JANELA, ALTURA_JANELA, "Donkey Kong");
    SetTargetFPS(60);

    // laco do jogo: cada volta e um quadro, redesenhado inteiro do zero
    while (!WindowShouldClose())
    {
        BeginDrawing();

        // a ordem das chamadas eh a ordem das camadas: fundo, mapa, texto
        ClearBackground(BLACK);
        desenharMapa(mapa);

        // y centraliza o texto na altura da linha 0, qualquer que seja a fonte
        DrawText("Fase 1", 5, (TAMANHO_TILE - FONTE_FASE) / 2, FONTE_FASE, WHITE);

        EndDrawing();
    }

    CloseWindow();

    return EXIT_SUCCESS;
}

/*
 * Lê o arquivo de mapa e preenche a matriz.
 *   mapa: matriz LINHAS x COLUNAS que será preenchida
 *   nome: nome do arquivo de mapa (ex.: "mapa1.txt")
 * Retorna false se o arquivo não puder ser aberto, true caso contrário.
 * Linhas curtas e linhas faltando são completadas com espaço (tile vazio).
 */
bool carregarMapa(char mapa[LINHAS][COLUNAS], const char *nome)
{
    FILE *arquivo = fopen(nome, "r");

    if (arquivo == NULL)
    {
        printf("Erro: nao foi possivel abrir o %s\n", nome);

        return false;
    }

    printf("Arquivo aberto\n");

    // 30 caracteres do mapa + '\r' + '\n' + '\0' (pior caso: arquivo CRLF lido no linux)
    // ler a linha inteira garante que cada fgets corresponda a uma linha do arquivo
    char linha[COLUNAS + 3];
    int contador = 0; // quantas linhas ja foram gravadas no mapa

    // contador < LINHAS vem primeiro: se o mapa ja estiver cheio, nem le a proxima linha
    // isso impede gravar fora da matriz quando o arquivo tem linhas a mais
    while (contador < LINHAS && fgets(linha, COLUNAS + 3, arquivo) != NULL)
    {

        // liga quando a linha acaba antes da coluna 30. a partir dai, tudo vira espaço
        // para não copiar o '\r', o '\n', o '\0' nem o lixo que sobrou no buffer
        bool fimDaLinha = false;

        for (int c = 0; c < COLUNAS; c++)
        {
            if (linha[c] == '\n' || linha[c] == '\r' || linha[c] == '\0')
            {
                fimDaLinha = true;
            }

            if (fimDaLinha)
            {
                mapa[contador][c] = ' ';
            }
            else
            {
                mapa[contador][c] = linha[c];
            }
        }
        contador++;
    }

    // se o arquivo tiver menos de 30 linhas, completa o resto do mapa com espaco
    for (int l = contador; l < LINHAS; l++)
    {
        for (int c = 0; c < COLUNAS; c++)
        {
            mapa[l][c] = ' ';
        }
    }

    fclose(arquivo);

    return true;
}

/*
 * desenha o mapa na tela, um quadrado colorido por caractere
 * deve ser chamada entre BeginDrawing e EndDrawing
 * na matriz é mapa[linha][coluna], mas na tela x = coluna e y = linha.
 */
void desenharMapa(char mapa[LINHAS][COLUNAS])
{

    for (int l = 0; l < LINHAS; l++)
    {
        for (int c = 0; c < COLUNAS; c++)
        {
            Color cor;

            switch (mapa[l][c])
            {
            case 'Z': // plataforma
                cor = RED;
                break;
            case 'H': // escada (so visual, sem efeito no jogo)
                cor = SKYBLUE;
                break;
            case 'S': // subida de escada (ponta de baixo)
                cor = BLUE;
                break;
            case 'D': // descida de escada (ponta de cima)
                cor = DARKBLUE;
                break;
            case 'P': // posição inicial do jogador
                cor = GREEN;
                break;
            case 'E': // inimigo
                cor = ORANGE;
                break;
            case 'F': // porta de saida (fim da fase)
                cor = GOLD;
                break;
            case ' ':     // vazio: nao desenha, fica a cor do fundo
                continue; // pula para a próxima coluna, sem chegar no DrawRectangle
            default:      // caractere invalido no arquivo: cor chamativa para achar o erro
                cor = MAGENTA;
                break;
            }

            DrawRectangle(c * TAMANHO_TILE, l * TAMANHO_TILE, TAMANHO_TILE, TAMANHO_TILE, cor);
        }
    }
}