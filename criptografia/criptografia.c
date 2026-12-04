#include <stdio.h>

#include "criptografia.h"

static int indice(int c) {
    if (c >= 32 && c <= 126) return c - 32;
    return -1; // fora do alfabeto
}

static int caractere(int i) {
    return i + 32;
}

int criptografia(const char *nomeArquivo, int chave){
    int N = N_CARACTERES_ASCII;
    int chaveI = ((chave % N) + N) % N;

    FILE *arqEntrada = fopen(nomeArquivo, "rb");
    FILE *arqSaida = fopen("saida.txt", "wb");
    if (!arqEntrada || !arqSaida) return 1;

    int c;
    printf("Texto Criptografado:\n");
    while ((c = fgetc(arqEntrada)) != EOF){
        int i = indice(c);
        if (i >= 0){
            c = caractere((i + chave) % N);
        }
        fputc(c, arqSaida);
        printf("%c", c);
    }
    
    fclose(arqEntrada);
    fclose(arqSaida);
    return 0;
}