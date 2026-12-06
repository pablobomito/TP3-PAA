#ifndef GERENCIARMENU_H
#define GERENCIARMENU_H

#include "criptografia.h"

#define TAM_NOME 256

// Opcoes do Menu
// Menu da escolha da chave (Digitar ou Aleatorizar)
void escolherChave(int *chave, int *chaveDefinida);

// Retorna 1 se ha chave definida (pede para escolher se nao houver)
int garantirChave(int *chave, int *chaveDefinida);

// Menu da criptografacao do texto escolhido
void menuCriptografar(int *chave, int *chaveDefinida);

// Menu da descriptografacao do texto escolhido
void menuDescriptografar(int *chave, int *chaveDefinida);

// Menu da criptoanalise (analise de frequencia)
void menuCriptoanalise(int chave, int chaveDefinida);

// Menu Principal
void menuCesar(void);

#endif