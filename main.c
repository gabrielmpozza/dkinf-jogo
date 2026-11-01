/*
 * DKINF - donkey kong INF
 * trabalho final de algoritmos e programação (2026/2), UFRGS
 * Autor: Gabriel Machado Pozza
 *
 * jogo estilo donkey kong em C com raylib.
 */

#include <stdio.h>
#include <stdlib.h>
#include <raylib.h>
#include "jogador.h"
#include "inimigo.h"
#include "placar.h"

// fonte do "fase 1": menor que o tile, para caber na linha 0 do mapa
#define FONTE_FASE (TAMANHO_TILE - 5)
// fonte da mensagem de Venceu: maior, para destacar no centro da tela
#define FONTE_MENSAGEM (TAMANHO_TILE * 2)
// espaco entre o texto da mensagem e a borda do quadro branco
#define MARGEM_MENSAGEM (TAMANHO_TILE / 2)

typedef enum
{
    MENU,
    JOGANDO,
    PAUSA,
    FIM,
    DIGITAR_NOME,
    RANKING
} Estado;

bool reiniciarJogo(char mapa[LINHAS][COLUNAS], Jogador *jogador, bool *faseConcluida, Inimigo inimigos[MAX_INIMIGOS], int *quantidadeInimigos, float *acumuladorInimigos, const char *nomeMapa);
void navegarMenu(int *opcao, int quantidadeOpcoes);

int main()
{
    char mapa[LINHAS][COLUNAS] = {0};
    Jogador jogador;
    bool faseConcluida = false; // ao chegar na porta, trava o movimento
    Inimigo inimigos[MAX_INIMIGOS];
    int quantidadeInimigos;
    float acumuladorInimigos = 0.0;
    int fase = 1;
    char nomeMapa[20];
    snprintf(nomeMapa, sizeof(nomeMapa), "mapa%d.txt", fase);
    Estado estado = MENU;
    int opcaoMenu = 0;
    int opcaoPausa = 0;
    bool sair = false;
    TIPO_PLACAR placar[MAX_PLACAR];
    char nomeDigitado[20] = "";
    int tamanhoNome = 0;
    int tecla = 0;

    carregarPlacar(placar);

    if (!reiniciarJogo(mapa, &jogador, &faseConcluida, inimigos, &quantidadeInimigos, &acumuladorInimigos, nomeMapa))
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
    SetExitKey(KEY_NULL);

    // laco do jogo: cada volta e um quadro, redesenhado inteiro do zero
    while (!WindowShouldClose() && !sair)
    {
        switch (estado)
        {
        case MENU:

            navegarMenu(&opcaoMenu, 3);

            if (IsKeyPressed(KEY_ENTER))
            {
                if (opcaoMenu == 0)
                {
                    fase = 1;
                    snprintf(nomeMapa, sizeof(nomeMapa), "mapa%d.txt", fase);
                    if (!reiniciarJogo(mapa, &jogador, &faseConcluida, inimigos, &quantidadeInimigos, &acumuladorInimigos, nomeMapa))
                    {
                        CloseWindow();
                        return EXIT_FAILURE;
                    }
                    estado = JOGANDO;
                }
                else if (opcaoMenu == 1)
                {
                    estado = RANKING;
                }
                else if (opcaoMenu == 2)
                {
                    sair = true;
                }
            }

            break;
        case JOGANDO:
            if (IsKeyPressed(KEY_TAB))
            {
                estado = PAUSA;
                opcaoPausa = 0;
                break;
            }
            // toda a atualizacao para depois da vitoria: nada mais se move
            if (!faseConcluida)
            {
                // acumulador: soma o tempo real de cada quadro e move os inimigos
                // a cada (1 / VELOCIDADE_INIMIGO) segundos, independente do FPS
                acumuladorInimigos += GetFrameTime();

                if (acumuladorInimigos >= (1.0 / VELOCIDADE_INIMIGO))
                {
                    moverInimigos(mapa, inimigos, quantidadeInimigos);
                    acumuladorInimigos -= 1.0 / VELOCIDADE_INIMIGO;
                }

                // colisao verificada duas vezes: depois dos inimigos e depois do jogador;
                // com uma so, eles poderiam trocar de lugar sem nunca estar na mesma casa
                // morrer eh game over: volta para a fase 1 com o tempo zerado
                if (colidiuComInimigo(jogador.posicao, inimigos, quantidadeInimigos))
                {
                    jogador.vivo = false;
                    estado = FIM;
                    break;
                }

                // a cada quadro: primeiro atualiza (teclado, movimento), depois desenha
                if (!faseConcluida)
                {
                    jogador.tempo += GetFrameTime();
                    moverJogador(&jogador, mapa);
                }

                if (colidiuComInimigo(jogador.posicao, inimigos, quantidadeInimigos))
                {
                    jogador.vivo = false;
                    estado = FIM;
                    break;
                }

                // porta: carrega o proximo mapa; se nao existir, acabaram as fases e eh vitoria
                // o tempo eh guardado e devolvido para continuar contando entre as fases
                if (!faseConcluida && chegouNaSaida(jogador, mapa))
                {
                    float tempoAtual = jogador.tempo;

                    fase++;
                    snprintf(nomeMapa, sizeof(nomeMapa), "mapa%d.txt", fase);
                    if (!reiniciarJogo(mapa, &jogador, &faseConcluida, inimigos, &quantidadeInimigos, &acumuladorInimigos, nomeMapa))
                    {
                        estado = FIM;
                        fase--;
                    }
                    jogador.tempo = tempoAtual;
                }
            }
            break;
        case PAUSA:

            navegarMenu(&opcaoPausa, 3);

            if (IsKeyPressed(KEY_ENTER))
            {
                if (opcaoPausa == 0)
                {
                    estado = JOGANDO;
                }
                else if (opcaoPausa == 1)
                {
                    estado = MENU;
                }
                else if (opcaoPausa == 2)
                {
                    sair = true;
                }
            }

            break;
        case FIM:
            if (IsKeyPressed(KEY_ENTER))
            {
                if (jogador.vivo)
                {
                    if (posicaoNoPlacar(placar, jogador.tempo) != -1)
                    {
                        nomeDigitado[0] = '\0';
                        tamanhoNome = 0;
                        estado = DIGITAR_NOME;
                    }
                    else
                    {
                        estado = MENU;
                    }
                }
                else
                {
                    estado = MENU;
                }
            }
            break;
        case DIGITAR_NOME:

            tecla = GetCharPressed();

            if (tecla != 0 && tamanhoNome < 19)
            {
                nomeDigitado[tamanhoNome] = tecla;
                tamanhoNome++;
                nomeDigitado[tamanhoNome] = '\0';
            }

            if (IsKeyPressed(KEY_BACKSPACE) && tamanhoNome > 0)
            {
                tamanhoNome--;
                nomeDigitado[tamanhoNome] = '\0';
            }

            if (IsKeyPressed(KEY_ENTER) && tamanhoNome > 0)
            {
                int posicao = posicaoNoPlacar(placar, jogador.tempo);
                inserirNoPlacar(placar, posicao, nomeDigitado, jogador.tempo);
                salvarPlacar(placar);
                estado = RANKING;
            }

            break;
        case RANKING:
            if (IsKeyPressed(KEY_ENTER))
            {
                estado = MENU;
            }
            break;
        }

        BeginDrawing();

        // a ordem das chamadas eh a ordem das camadas: fundo, mapa, jogador, texto
        ClearBackground(BLACK);

        switch (estado)
        {
        case MENU:
            DrawText("Donkey Kong", (LARGURA_JANELA - MeasureText("Donkey Kong", FONTE_MENSAGEM)) / 2, ALTURA_JANELA / 4, FONTE_MENSAGEM, GOLD);
            DrawText("Novo jogo", (LARGURA_JANELA - MeasureText("Novo jogo", FONTE_FASE)) / 2, ALTURA_JANELA / 2, FONTE_FASE, opcaoMenu == 0 ? GOLD : WHITE);
            DrawText("Ranking", (LARGURA_JANELA - MeasureText("Ranking", FONTE_FASE)) / 2, ALTURA_JANELA / 2 + 2 * FONTE_FASE, FONTE_FASE, opcaoMenu == 1 ? GOLD : WHITE);
            DrawText("Sair", (LARGURA_JANELA - MeasureText("Sair", FONTE_FASE)) / 2, ALTURA_JANELA / 2 + 4 * FONTE_FASE, FONTE_FASE, opcaoMenu == 2 ? GOLD : WHITE);
            break;
        case JOGANDO:
            desenharMapa(mapa);
            desenharJogador(jogador);
            desenharInimigos(inimigos, quantidadeInimigos);

            // y centraliza o texto na altura da linha 0, qualquer que seja a fonte
            DrawText(TextFormat("Fase %d", fase), 5, (TAMANHO_TILE - FONTE_FASE) / 2, FONTE_FASE, WHITE);
            DrawText(TextFormat("Tempo: %.2f", jogador.tempo), LARGURA_JANELA / 2, (TAMANHO_TILE - FONTE_FASE) / 2, FONTE_FASE, WHITE);

            if (faseConcluida)
            {
                // centraliza: posicao = (espaco da janela - tamanho do texto) / 2
                // o quadro branco fica uma margem maior que o texto em cada lado
                int largura = MeasureText("Venceu", FONTE_MENSAGEM);
                int x = (LARGURA_JANELA - largura) / 2;
                int y = (ALTURA_JANELA - FONTE_MENSAGEM) / 2;
                DrawRectangle(x - MARGEM_MENSAGEM, y - MARGEM_MENSAGEM, largura + 2 * MARGEM_MENSAGEM, FONTE_MENSAGEM + 2 * MARGEM_MENSAGEM, WHITE);
                DrawText("Venceu", x, y, FONTE_MENSAGEM, GOLD);
            }
            break;
        case PAUSA:
            DrawText("Pausado", (LARGURA_JANELA - MeasureText("Pausado", FONTE_MENSAGEM)) / 2, ALTURA_JANELA / 4, FONTE_MENSAGEM, GOLD);
            DrawText("Continuar", (LARGURA_JANELA - MeasureText("Continuar", FONTE_FASE)) / 2, ALTURA_JANELA / 2, FONTE_FASE, opcaoPausa == 0 ? GOLD : WHITE);
            DrawText("Voltar ao menu", (LARGURA_JANELA - MeasureText("Voltar ao menu", FONTE_FASE)) / 2, ALTURA_JANELA / 2 + 2 * FONTE_FASE, FONTE_FASE, opcaoPausa == 1 ? GOLD : WHITE);
            DrawText("Sair", (LARGURA_JANELA - MeasureText("Sair", FONTE_FASE)) / 2, ALTURA_JANELA / 2 + 4 * FONTE_FASE, FONTE_FASE, opcaoPausa == 2 ? GOLD : WHITE);
            break;
        case FIM:
            if (jogador.vivo)
            {
                DrawText("Vitoria", (LARGURA_JANELA - MeasureText("Vitoria", FONTE_MENSAGEM)) / 2, ALTURA_JANELA / 4, FONTE_MENSAGEM, GOLD);
            }
            else
            {
                DrawText("Game over", (LARGURA_JANELA - MeasureText("Game over", FONTE_MENSAGEM)) / 2, ALTURA_JANELA / 4, FONTE_MENSAGEM, RED);
            }

            DrawText(TextFormat("Tempo: %.2f", jogador.tempo),
                     (LARGURA_JANELA - MeasureText(TextFormat("Tempo: %.2f", jogador.tempo), FONTE_FASE)) / 2,
                     ALTURA_JANELA / 2, FONTE_FASE, WHITE);

            DrawText("Enter para voltar ao menu",
                     (LARGURA_JANELA - MeasureText("Enter para voltar ao menu", FONTE_FASE)) / 2,
                     ALTURA_JANELA / 2 + 4 * FONTE_FASE, FONTE_FASE, GRAY);

            break;
        case DIGITAR_NOME:
            DrawText("Novo recorde!", (LARGURA_JANELA - MeasureText("Novo recorde!", FONTE_MENSAGEM)) / 2, ALTURA_JANELA / 4, FONTE_MENSAGEM, GOLD);
            DrawText("Digite seu nome:", (LARGURA_JANELA - MeasureText("Digite seu nome:", FONTE_FASE)) / 2, ALTURA_JANELA / 2, FONTE_FASE, WHITE);
            DrawText(nomeDigitado, (LARGURA_JANELA - MeasureText(nomeDigitado, FONTE_FASE)) / 2, ALTURA_JANELA / 2 + 2 * FONTE_FASE, FONTE_FASE, GOLD);
            DrawText("Enter para confirmar", (LARGURA_JANELA - MeasureText("Enter para confirmar", FONTE_FASE)) / 2, ALTURA_JANELA / 2 + 4 * FONTE_FASE, FONTE_FASE, GRAY);
            break;
        case RANKING:
            DrawText("Ranking", (LARGURA_JANELA - MeasureText("Ranking", FONTE_MENSAGEM)) / 2, ALTURA_JANELA / 8, FONTE_MENSAGEM, GOLD);

            // posicoes vazias (tempo == TEMPO_VAZIO) nao sao desenhadas
            for (int i = 0; i < MAX_PLACAR; i++)
            {
                if (placar[i].tempo != TEMPO_VAZIO)
                {
                    // cada linha desce 30px; tres colunas com x fixo para alinhar
                    int y = ALTURA_JANELA / 4 + i * (FONTE_FASE + 10);

                    DrawText(TextFormat("%d.", i + 1), 5 * TAMANHO_TILE, y, FONTE_FASE, WHITE);
                    DrawText(placar[i].nome, 8 * TAMANHO_TILE, y, FONTE_FASE, WHITE);
                    DrawText(TextFormat("%.2f", placar[i].tempo), 21 * TAMANHO_TILE, y, FONTE_FASE, WHITE);
                }
            }

            if (placar[0].tempo == TEMPO_VAZIO)
            {
                DrawText("Nenhum recorde ainda", (LARGURA_JANELA - MeasureText("Nenhum recorde ainda", FONTE_FASE)) / 2, ALTURA_JANELA / 2, FONTE_FASE, WHITE);
            }

            DrawText("Enter para voltar ao menu", (LARGURA_JANELA - MeasureText("Enter para voltar ao menu", FONTE_FASE)) / 2, ALTURA_JANELA - 4 * FONTE_FASE, FONTE_FASE, GRAY);
            break;
        }

        EndDrawing();
    }

    CloseWindow();

    return EXIT_SUCCESS;
}

// deixa o jogo no estado inicial da fase indicada: recarrega o mapa e os inimigos,
// zera o tempo e o acumulador; serve para comecar o jogo e para reiniciar ao morrer
bool reiniciarJogo(char mapa[LINHAS][COLUNAS], Jogador *jogador, bool *faseConcluida, Inimigo inimigos[MAX_INIMIGOS], int *quantidadeInimigos, float *acumuladorInimigos, const char *nomeMapa)
{
    if (!carregarMapa(mapa, nomeMapa, &jogador->posicao))
    {
        return false;
    }

    carregarInimigos(mapa, inimigos, quantidadeInimigos);

    jogador->tempo = 0.0;
    jogador->vivo = true;
    *faseConcluida = false;
    *acumuladorInimigos = 0.0;

    return true;
}

void navegarMenu(int *opcao, int quantidadeOpcoes)
{
    if (IsKeyPressed(KEY_DOWN))
    {
        (*opcao)++;
        if (*opcao > (quantidadeOpcoes - 1))
        {
            *opcao = 0;
        }
    }
    else if (IsKeyPressed(KEY_UP))
    {
        (*opcao)--;
        if (*opcao < 0)
        {
            *opcao = (quantidadeOpcoes - 1);
        }
    }
}
