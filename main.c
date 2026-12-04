#include <stdio.h>

#include "./Criptografia/criptografia.h"

int main(int argc, char*argv[]) {
    if(argc != 2){
        printf("Uso: %s <arquivo de entrada> \n", argv[0]);
        return 1;
    }

    int chave = 3;
    criptografia(argv[1], chave);

    return 0;
}

/*

gcc main.c criptografia/criptografia.c -o p

*/