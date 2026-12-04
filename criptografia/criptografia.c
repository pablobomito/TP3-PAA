#include <stdio.h>
#include <stdlib.h>

#include "criptografia.h"

static int indice(int c){
    if (c >= 32 && c <= 126) return c - 32;
    return -1; // fora do alfabeto
}

static int caractere(int i){
    return i + 32;
}

int gerarChave(){
    return rand() % N_CARACTERES_ASCII;
}

int criptografar(const char *entrada, const char *saida, int chave){
    int N = N_CARACTERES_ASCII;
    int chaveI = ((chave % N) + N) % N;

    FILE *arqEntrada = fopen(entrada, "rb");
    FILE *arqSaida = fopen(saida, "wb");
    if (!arqEntrada || !arqSaida) return 1;

    int c;
    printf("\nTexto Criptografado:\n");
    while ((c = fgetc(arqEntrada)) != EOF){
        int i = indice(c);
        if (i >= 0){
            c = caractere((i + chaveI) % N);
        }
        fputc(c, arqSaida);
        printf("%c", c);
    }
    printf("\n");
    
    fclose(arqEntrada);
    fclose(arqSaida);
    return 0;
}

int descriptografar(const char *entrada, const char *saida, int chave){
    int N = N_CARACTERES_ASCII;
    int chaveI = ((chave % N) + N) % N;

    FILE *arqEntrada = fopen(entrada, "rb");
    FILE *arqSaida = fopen(saida, "wb");
    if (!arqEntrada || !arqSaida) return 1;

    int c;
    printf("\nTexto Criptografado:\n");
    while ((c = fgetc(arqEntrada)) != EOF){
        int i = indice(c);
        if (i >= 0){
            c = caractere((i - chaveI + N) % N);
        }
        fputc(c, arqSaida);
        printf("%c", c);
    }
    printf("\n");
    
    fclose(arqEntrada);
    fclose(arqSaida);
    return 0;
}