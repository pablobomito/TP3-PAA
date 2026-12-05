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

static const double FREQ_PT[26] = {
    14.63, 1.04, 3.88, 4.99, 12.57, 1.02, 1.30, 1.28, 6.18, // a-i
     0.40, 0.02, 2.78, 4.74,  5.05, 10.73, 2.52, 1.20, 6.53, // j-r
     7.81, 4.34, 4.63, 1.67,  0.01, 0.21, 0.01, 0.47         // s-z
};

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
    printf("\nTexto Descriptografado:\n"); // corrigido de Criptografado para Descriptografado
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

int ocorrencias(const char *cripto, const char *saida, int chave){
    FILE *arqEntrada = fopen(cripto, "rb");
    if (!arqEntrada) return 1;

    int melhorChave = 0; 
    int c;
    int total = 0;
    int v[95] = {0};

    while ((c = fgetc(arqEntrada)) != EOF){
        int i = indice(c);
        if (i >= 0){
            v[i] = v[i] + 1;
            total++;
        }
    }
    fclose(arqEntrada);

   
    for (int i = 0; i < 95; i++){
        if (v[i] > 0){
            double contador = (v[i] * 100.0) / total;
            printf("'%c': %.2f%%\n", caractere(i), contador);
        }
    }
    double menorErro = 1000000000.0;
    
    // 2. Laço invertido (k por fora, i por dentro) e vetor letras zerado a cada palpite k
    for (int k = 0; k < 95; k++){
        int letras[26] = {0};
        int totalLetras = 0;
        
        
        for (int i = 0; i < 95; i++){
            if (v[i] > 0){
                c = caractere((i - k + 95) % 95);
                if (c >= 'a' && c <= 'z'){
                    letras[c - 'a'] += v[i];
                    totalLetras += v[i];
                }
                else if (c >= 'A' && c <= 'Z'){
                    letras[c - 'A'] += v[i]; 
                    totalLetras += v[i];
                }
            }
        }
                if (totalLetras==0)
                    {
                        continue;
                    }
                double erro = 0.0;
                for (int j = 0; j < 26; j++)
                    {
                        double freqObs = (letras[j] * 100.0) / totalLetras;
                       erro+= (freqObs-FREQ_PT[j])*(freqObs-FREQ_PT[j]);}
                       if (erro<menorErro)
                        {
                            menorErro=erro;
                            melhorChave  = k;
                        
                        
                    }
            }
            printf("\nChute da chave: %d\n", melhorChave);
            printf("Chave real: %d\n", chave);
             return 0;
        }

        
    

    
