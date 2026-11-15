#include <stdio.h>
#include <raylib.h>
#include <string.h>
#include "mapa.h"

/*
 * Lê o arquivo de mapa e preenche a matriz.
 *   mapa: matriz LINHAS x COLUNAS que será preenchida
 *   nome: nome do arquivo de mapa (ex.: "mapa1.txt")
 *   inicioJogador: onde a função grava a posição do P encontrado no arquivo
 * Retorna false se o arquivo não puder ser aberto ou se não tiver exatamente um P,
 * ou se nao tiver nenhum F; true caso contrário.
 * O P é tirado da matriz (vira espaço): a matriz guarda só o que não se move.
 * Caracteres desconhecidos viram espaço, com aviso no terminal.
 * Linhas curtas e linhas faltando são completadas com espaço (tile vazio).
 * Linhas maiores que 30 colunas são cortadas, sem deslocar as de baixo.
 */
bool carregarMapa(char mapa[LINHAS][COLUNAS], const char *nome, Posicao *inicioJogador)
{
    FILE *arquivo = fopen(nome, "r");

    if (arquivo == NULL)
    {
        printf("Erro: nao foi possivel abrir o %s\n", nome);

        return false;
    }

    // 30 caracteres do mapa + '\r' + '\n' + '\0' (pior caso: arquivo CRLF lido no linux)
    // ler a linha inteira garante que cada fgets corresponda a uma linha do arquivo
    char linha[COLUNAS + 3];
    int contador = 0; // quantas linhas ja foram gravadas no mapa
    // o mapa precisa de exatamente um P e pelo menos um F; conferido no final
    int quantidadeP = 0;
    int quantidadeF = 0;

    // contador < LINHAS vem primeiro: se o mapa ja estiver cheio, nem le a proxima linha
    // isso impede gravar fora da matriz quando o arquivo tem linhas a mais
    while (contador < LINHAS && fgets(linha, COLUNAS + 3, arquivo) != NULL)
    {

        // liga quando a linha acaba antes da coluna 30. a partir dai, tudo vira espaço
        // para não copiar o '\r', o '\n', o '\0' nem o lixo que sobrou no buffer
        bool fimDaLinha = false;

        for (int c = 0; c < COLUNAS; c++)
        {
            // '\n': fim normal; '\r': arquivo CRLF; '\0': ultima linha sem Enter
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
                if (linha[c] == 'P')
                {
                    mapa[contador][c] = ' ';
                    inicioJogador->linha = contador;
                    inicioJogador->coluna = c;
                    quantidadeP++;
                }
                else
                {
                    // so passam os caracteres do enunciado; o E fica, porque o carregarInimigos ainda vai procura-lo
                    if (linha[c] == 'Z' || linha[c] == 'H' || linha[c] == 'S' || linha[c] == 'D' || linha[c] == 'F' || linha[c] == 'E' || linha[c] == ' ')
                    {
                        if (linha[c] == 'F')
                        {
                            quantidadeF++;
                        }
                        mapa[contador][c] = linha[c];
                    }
                    else
                    {
                        printf("Aviso: caractere invalido '%c' no %s (linha %d, coluna %d); tratado como vazio\n", linha[c], nome, contador + 1, c + 1);
                        mapa[contador][c] = ' ';
                    }
                }
            }
        }

        // linha maior que o buffer: o resto dela ficou no arquivo;
        // descarta ate o '\n' para nao virar uma linha falsa do mapa
        // strlen > 0: protege contra linha que comeca com '\0', que faria ler linha[-1]
        if (strlen(linha) > 0 && linha[strlen(linha) - 1] != '\n')
        {
            int ch = fgetc(arquivo);
            while (ch != '\n' && ch != EOF)
            {
                ch = fgetc(arquivo);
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

    if (quantidadeP == 0)
    {
        printf("Erro: o %s nao tem posicao inicial do jogador (P)\n", nome);
        return false;
    }
    else if (quantidadeP > 1)
    {
        printf("Erro: o %s tem %d posicoes iniciais do jogador (P), mas deve ter so uma\n", nome, quantidadeP);
        return false;
    }
    else if (quantidadeF == 0)
    {
        printf("Erro: o %s nao tem porta de saida (F)\n", nome);
        return false;
    }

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
            case 'H': // escada: conta como chao, mas so se sobe pelo S
                cor = SKYBLUE;
                break;
            case 'S': // subida de escada (ponta de baixo)
                cor = BLUE;
                break;
            case 'D': // descida de escada (ponta de cima)
                cor = DARKBLUE;
                break;
            case 'F': // porta de saida (fim da fase)
                cor = GOLD;
                break;
            case ' ':     // vazio: nao desenha, fica a cor do fundo
                continue; // pula para a próxima coluna, sem chegar no DrawRectangle
            default:      // nao deveria acontecer (o carregarMapa ja troca invalidos); magenta para achar o erro
                cor = MAGENTA;
                break;
            }

            DrawRectangle(c * TAMANHO_TILE, l * TAMANHO_TILE, TAMANHO_TILE, TAMANHO_TILE, cor);
        }
    }
}

// so testa se o arquivo abre, sem ler nada; usada para saber se acabaram as fases
bool mapaExiste(const char *nome)
{
    FILE *arquivo = fopen(nome, "r");

    if (arquivo == NULL)
    {
        return false;
    }

    fclose(arquivo);

    return true;
}