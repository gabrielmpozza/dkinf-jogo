## Progresso
- Semana 1: leitura do mapa do arquivo e desenho na janela
- Semana 2: módulos (mapa, jogador), movimento, escadas e porta de saída
- Semana 3: inimigos, colisão, reinício, cronômetro e várias fases
- Semana 4: menu inicial, pausa (TAB), telas de vitória e game over, placar top 10 salvo em `placar.bin` e tela de ranking

## Decisões
- O H também conta como chão: no topo da escada, o D fica em cima de um H,
  e sem isso o jogador não conseguiria voltar para o D e descer.
- O jogador tem uma vida: ao morrer, é game over e o jogo volta para a fase 1
  com o tempo zerado, como no Donkey Kong original ao perder a última vida.
- O tempo é o total do jogo: continua ao passar de fase e só zera ao morrer.
- O Esc não fecha o jogo, para o jogador não perder a partida por engano.
  Para sair, use o "Sair" do menu ou o X da janela.
- O jogador tem uma vida: ao morrer, vai para a tela de game over e volta ao menu.
  Só a vitória (terminar todas as fases) concorre ao ranking, pelo tempo total.
- Pausa no TAB: o Esc está desativado para não fechar o jogo sem querer
- Ranking ordenado por tempo total (menor é melhor); só entram vitórias
- Nome no ranking: até 19 letras, não aceita nome vazio
- `placar.bin` não vai para o repositório: é gerado pelo jogo