<p align="center"><img src="docs/icone.svg" width="360" alt="DKINF"/></p>

# DKINF – Donkey Kong INF

Jogo de plataforma no estilo Donkey Kong, escrito em **C** com a biblioteca **[Raylib](https://www.raylib.com/)**.

Trabalho final da disciplina **Algoritmos e Programação** (INF01202), Engenharia de Computação, **UFRGS** – 2026/2.

<p align="center"><img src="docs/gameplay.gif" width="600" alt="Gameplay"/></p>

## Funcionalidades

- Várias fases, cada uma carregada de um arquivo texto (`mapa1.txt`, `mapa2.txt`, ...)
- Movimento com escadas, inimigos com colisão e porta de saída em cada fase
- Cronômetro do tempo total da partida
- Menu inicial, pausa, telas de vitória e de game over
- Ranking com os 10 melhores tempos, salvo em arquivo binário (`placar.bin`)
- Validação dos mapas: arquivos com erro são tratados sem travar o jogo, com uma pasta de testes cobrindo cada caso

## Controles

| Tecla | Ação |
|---|---|
| ← / → ou A / D | andar |
| ↑ ou W (em cima de um S) | subir a escada |
| ↓ ou S (em cima de um D) | descer a escada |
| TAB | pausar |
| ↑ / ↓ e Enter | navegar nos menus e confirmar |
| Backspace | apagar letra do nome no ranking |

## Como compilar e rodar

Windows, com MinGW (gcc) e Raylib instalados:

```
gcc main.c mapa.c jogador.c inimigo.c placar.c -o main.exe -Wall -Wextra -lraylib -lopengl32 -lgdi32 -lwinmm
.\main.exe
```

Os arquivos de mapa precisam estar na mesma pasta do executável.

## Estrutura do código

| Módulo | Responsabilidade |
|---|---|
| `main.c` | laço do jogo, estados (menu, jogo, pausa, vitória, game over, ranking) e desenho das telas |
| `mapa.c` / `mapa.h` | leitura e validação dos arquivos de mapa, desenho do cenário |
| `jogador.c` / `jogador.h` | movimento do jogador, escadas e chegada à saída |
| `inimigo.c` / `inimigo.h` | movimento dos inimigos e colisão com o jogador |
| `placar.c` / `placar.h` | leitura e gravação do ranking em arquivo binário |

## Formato dos mapas

Cada mapa é um arquivo texto de 30 × 30 caracteres:

| Caractere | Significado |
|---|---|
| `P` | posição inicial do jogador (exatamente um) |
| `E` | inimigo |
| `Z` | plataforma |
| `H` | escada |
| `S` | pé da escada (ponto para subir) |
| `D` | topo da escada (ponto para descer) |
| `F` | saída da fase (pelo menos uma) |

O jogo avança para o próximo `mapaN.txt` ao chegar na saída. A vitória acontece quando o próximo arquivo não existe.

## Decisões de projeto

- O `H` também conta como chão. No topo da escada o `D` fica sobre um `H`, e sem isso a escada só funcionaria num sentido.
- O jogador tem uma vida: ao morrer, vai para a tela de game over e depois volta ao menu.
- O Esc fica desativado para o jogo não fechar por engano. Para sair, use o "Sair" do menu ou o X da janela.
- Só vitórias entram no ranking, ordenadas pelo menor tempo total.
- Mapas com erro: sem `P`, com mais de um `P` ou sem `F`, o jogo mostra a mensagem no terminal e fecha. Caracteres desconhecidos viram espaço com aviso. Linhas curtas são completadas e linhas longas são cortadas. Fins de linha do Windows e do Linux funcionam igual.

## Relatório

O relatório completo do trabalho está em [`Relatorio_DKINF_GabrielMachadoPozza.pdf`](Relatorio_DKINF_GabrielMachadoPozza.pdf).
