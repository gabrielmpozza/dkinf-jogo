# Mapas de teste

Cada arquivo é uma cópia do `mapa1.txt` com um defeito. Para rodar um teste
(PowerShell, na pasta do projeto):

```
Copy-Item testes\sem_p.txt mapa1.txt
.\main.exe
git restore mapa1.txt
```

Os avisos aparecem **duas vezes** no terminal: o mapa é lido ao abrir o jogo e de novo no "Novo jogo".

| Arquivo | Defeito | Comportamento esperado |
|---|---|---|
| `sem_p.txt` | nenhum P | erro "nao tem posicao inicial do jogador (P)"; o jogo não abre |
| `dois_p.txt` | dois P | erro "tem 2 posicoes iniciais do jogador (P)"; o jogo não abre |
| `sem_f.txt` | nenhum F | erro "nao tem porta de saida (F)"; o jogo não abre |
| `vazio.txt` | arquivo vazio | erro de P (não tem P); o jogo não abre |
| `poucas_linhas.txt` | só 27 linhas | mapa normal; as linhas que faltam viram vazio |
| `linhas_curtas.txt` | linhas sem os espaços do fim | mapa normal; o que falta vira vazio |
| `linha_longa.txt` | linha 9 com 40 caracteres | mapa normal, cortado na coluna 30, sem deslocar as linhas de baixo |
| `linhas_em_branco_no_fim.txt` | linhas em branco depois da 30ª | mapa normal; o excesso é ignorado |
| `caractere_invalido.txt` | um X (linha 15) e um TAB (linha 27) | dois avisos com linha e coluna; os dois viram buraco |
| `s_sem_d.txt` | S na linha 26, coluna 16, sem D acima | apertar para cima ali não faz nada; não trava |
| `inimigo_nas_bordas.txt` | E nas colunas 1 e 30 da linha 26 (o P está no alto, longe deles) | os inimigos andam até a borda oposta e invertem; não trava. Leva uns 15 s para cada um cruzar o chão |
| `inimigos_demais.txt` | 29 E (limite: 20): 12 no topo, 14 na linha 8 e os 3 originais | aviso "9 inimigos ignorados"; o jogo roda com 20. Como a leitura vai de cima para baixo, os ignorados são os 6 últimos da linha 8 e os 3 originais |
| `fim_de_linha_windows.txt` | linhas terminadas em `\r\n` | mapa normal |
| `fim_de_linha_linux.txt` | linhas terminadas em `\n` | mapa normal |
