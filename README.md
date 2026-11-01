## Progresso
- Semana 1: leitura do mapa do arquivo e desenho na janela
- Semana 2: módulos (mapa, jogador), movimento, escadas e porta de saída
- Semana 3: inimigos, colisão, reinício, cronômetro e várias fases
- Semana 4: menu inicial, pausa (TAB), telas de vitória e game over, placar top 10 salvo em `placar.bin` e tela de ranking

## Decisões
- O H também conta como chão: no topo da escada, o D fica em cima de um H,
  e sem isso o jogador não conseguiria voltar para o D e descer.
- O jogador tem uma vida, como no Donkey Kong original ao perder a última vida:
  ao morrer, vai para a tela de game over e depois volta ao menu.
- O tempo é o total do jogo: continua ao passar de fase e zera a cada novo jogo.
- A pausa é no TAB. O Esc está desativado, para o jogador não fechar o jogo por engano;
  para sair, use o "Sair" do menu ou o X da janela.
- Ranking: só vitórias (terminar todas as fases) entram, ordenadas pelo tempo total
  (menor é melhor). Guarda os 10 melhores.
- Nome no ranking: até 19 letras; não aceita nome vazio.
- O `placar.bin` não vai para o repositório: ele é gerado pelo jogo.