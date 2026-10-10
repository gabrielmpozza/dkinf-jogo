#include <stdio.h>
#include <stdlib.h>

int main(){

    FILE *file = fopen("mapa1.txt", "r");

    if(file == NULL){
        printf("Erro: nao foi possivel abrir mapa1.txt\n");

        return EXIT_FAILURE;
    } 
        
    printf("Arquivo aberto\n");
    

    return EXIT_SUCCESS;
}