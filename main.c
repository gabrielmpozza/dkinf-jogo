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
    int contador = 0;

    while(fgets(linha, COLUNA+3, file) != NULL){
        contador++;
        printf("%2d|%s", contador, linha);
    }
    
    fclose(file);

    return EXIT_SUCCESS;
}