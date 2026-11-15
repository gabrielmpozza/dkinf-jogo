# DKINF – Donkey Kong INF

Trabalho Final de Algoritmos e Programação (2026/2), UFRGS.
Autor: Gabriel Machado Pozza

Jogo estilo Donkey Kong em C com a biblioteca Raylib.

## Como compilar e rodar

Sistema operacional: Windows, com MinGW (gcc) e Raylib instalados.

```
gcc main.c mapa.c jogador.c inimigo.c placar.c -o main.exe -Wall -Wextra -lraylib -lopengl32 -lgdi32 -lwinmm
.\main.exe
```

## Controles

- ← / → ou A / D: andar
- ↑ / W em cima de um S: subir a escada
- ↓ / S em cima de um D: descer a escada
- TAB: pausar
- ↑ / ↓ e Enter: navegar nos menus

## Progresso
- Semana 1: leitura do mapa do arquivo e desenho na janela
- Semana 2: módulos (mapa, jogador), movimento, escadas e porta de saída
- Semana 3: inimigos, colisão, reinício, cronômetro e várias fases
- Semana 4: menu inicial, pausa (TAB), telas de vitória e game over, placar top 10 salvo em `placar.bin` e tela de ranking
- Semana 5: zero avisos com `-Wall -Wextra`, tratamento de mapas quebrados, pasta `testes/`, constantes no lugar de valores mágicos e 2 mapas definitivos

## Decisões

### Jogo
- O H também conta como chão: no topo da escada, o D fica em cima de um H,
  e sem isso a escada só funcionaria num sentido.
- O jogador tem uma vida, como no Donkey Kong original ao perder a última vida:
  ao morrer, vai para a tela de game over e depois volta ao menu.
- O tempo é o total do jogo: continua ao passar de fase e zera a cada novo jogo.
- A pausa é no TAB. O Esc está desativado, para o jogador não fechar o jogo por engano;
  para sair, use o "Sair" do menu ou o X da janela.
- Ranking: só vitórias (terminar todas as fases) entram, ordenadas pelo tempo total
  (menor é melhor). Guarda os 10 melhores.
- Nome no ranking: até 19 letras; não aceita nome vazio.
- O `placar.bin` não vai para o repositório: ele é gerado pelo jogo.

### Fases
- As fases são `mapa1.txt`, `mapa2.txt`, `mapa3.txt`... O jogo carrega a próxima ao chegar na porta,
  e a vitória acontece quando o próximo arquivo não existe.
- `mapa1.txt` e `mapa2.txt` são os mapas próprios; o `mapa3.txt` é o mapa de exemplo do enunciado.

### Mapas quebrados
- Mapa sem P, com mais de um P ou sem F: é erro de quem fez o mapa. O jogo mostra
  a mensagem no terminal e fecha, mesmo no meio da partida (não conta como vitória).
- Caractere desconhecido (ou TAB): vira espaço, com aviso no terminal dizendo linha e coluna.
- Linhas curtas ou arquivo com menos de 30 linhas: o que falta vira espaço.
- Linhas com mais de 30 colunas: o excesso é ignorado, sem deslocar as linhas de baixo.
- Linhas a mais depois da 30ª: são ignoradas.
- Arquivos com fim de linha do Windows (`\r\n`) e do Linux (`\n`) funcionam igual.
- Mais inimigos que `MAX_INIMIGOS` (20): os excedentes são ignorados, com aviso no terminal.
- Cada um desses casos tem um mapa em `testes/`, e o `testes/LEIAME.md` explica como rodar.