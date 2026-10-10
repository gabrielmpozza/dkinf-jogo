#include <stdio.h>
#include <stdlib.h>

#define COLUNA 30

int main(){

    FILE *file = fopen("mapa1.txt", "r");

    if(file == NULL){
        printf("Erro: nao foi possivel abrir mapa1.txt\n");

        return EXIT_FAILURE;
    } 
        
    printf("Arquivo aberto\n");

    char linha[COLUNA + 3];

    fgets(linha, COLUNA + 3, file);

    printf("|%s|\n", linha);
    
    fclose(file);

    return EXIT_SUCCESS;
}