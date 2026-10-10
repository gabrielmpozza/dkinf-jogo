#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <raylib.h>

#define COLUNAS 30
#define LINHAS 30
#define TAMANHO_TILE 25
#define LARGURA_JANELA (TAMANHO_TILE * COLUNAS)
#define ALTURA_JANELA (TAMANHO_TILE * LINHAS)
#define FONTE_FASE TAMANHO_TILE - 5

bool carregarMapa(char mapa[LINHAS][COLUNAS], const char *nome);
void desenharMapa(char mapa[LINHAS][COLUNAS]);

int main()
{
    char mapa[LINHAS][COLUNAS] = {0};

    if (!carregarMapa(mapa, "mapa1.txt"))
    {
        return EXIT_FAILURE;
    }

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

    while (!WindowShouldClose())
    {
        BeginDrawing();

        ClearBackground(BLACK);
        desenharMapa(mapa);
        DrawText("Fase 1", 5, (TAMANHO_TILE - FONTE_FASE) / 2, FONTE_FASE, WHITE);

        EndDrawing();
    }

    CloseWindow();

    return EXIT_SUCCESS;
}

bool carregarMapa(char mapa[LINHAS][COLUNAS], const char *nome)
{
    FILE *arquivo = fopen(nome, "r");

    if (arquivo == NULL)
    {
        printf("Erro: nao foi possivel abrir o %s\n", nome);

        return false;
    }

    printf("Arquivo aberto\n");

    char linha[COLUNAS + 3];
    int contador = 0;

    while (contador < LINHAS && fgets(linha, COLUNAS + 3, arquivo) != NULL)
    {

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

void desenharMapa(char mapa[LINHAS][COLUNAS])
{

    for (int l = 0; l < LINHAS; l++)
    {
        for (int c = 0; c < COLUNAS; c++)
        {
            Color cor;

            switch (mapa[l][c])
            {
            case 'Z':
                cor = RED;
                break;
            case 'H':
                cor = SKYBLUE;
                break;
            case 'S':
                cor = BLUE;
                break;
            case 'D':
                cor = DARKBLUE;
                break;
            case 'P':
                cor = GREEN;
                break;
            case 'E':
                cor = ORANGE;
                break;
            case 'F':
                cor = GOLD;
                break;
            case ' ':
                continue;
            default:
                cor = MAGENTA;
                break;
            }

            DrawRectangle(c * TAMANHO_TILE, l * TAMANHO_TILE, TAMANHO_TILE, TAMANHO_TILE, cor);
        }
    }
}