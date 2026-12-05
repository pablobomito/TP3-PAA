#ifndef CRIPTOGRAFIA_H
#define CRIPTOGRAFIA_H

#define N_CARACTERES_ASCII 95

// Funcao de geracao de uma chave aleatoria
int gerarChave();

// Funcao de criptografao pela Cifra de Cesa
int criptografar(const char *entrada, const char *saida, int chave);

// Funcao de descriptografao pela Cifra de Cesa
int descriptografar(const char *entrada, const char *saida, int chave);
// função para ver as ocorrencias e escolher a melhar opção de k 
int ocorrencias(const char *cripto, const char *saida, int chave);
#endif