#include <stdio.h>
#include <string.h>

#include "gerenciarMenu.h"

static void lerLinha(char *string, int tamanho){
    if (fgets(string, tamanho, stdin) == NULL){
        string[0] = '\0';
        return;
    }
    string[strcspn(string, "\r\n")] = '\0';
}

// Mostra o prompt com o padrao; Enter vazio mantem o padrao
static void lerNomeArquivo(const char *prompt, const char *padrao, char *destino, int tamanho){
    printf("%s (padrao: %s): ", prompt, padrao);
    lerLinha(destino, tamanho);
    if (destino[0] == '\0'){
        strncpy(destino, padrao, tamanho - 1);
        destino[tamanho - 1] = '\0';
    }
}

// Retorna 1 se leu um inteiro valido, 0 caso contrario
static int lerInteiro(const char *prompt, int *valor){
    char linha[64];
    printf("%s", prompt);
    lerLinha(linha, sizeof linha);
    return sscanf(linha, "%d", valor) == 1;
}

// Menu da escolha da chave (Digitar ou Aleatorizar)
void escolherChave(int *chave, int *chaveDefinida){
    printf("\n--- Escolher chave ---\n");
    printf("1) Digitar uma chave\n");
    printf("2) Gerar uma chave aleatoria\n");

    int op;
    if (!lerInteiro("Opcao: ", &op)){
        printf("Entrada invalida.\n");
        return;
    }

    if (op == 1){
        int k;
        printf("A chave deve estar entre 0 e %d. Caso contrario, sera encontrado uma chave equivalente.\n", N_CARACTERES_ASCII - 1);
        if (!lerInteiro("Chave: ", &k)) {
            printf("Chave invalida.\n");
            return;
        }

        *chave = ((k % N_CARACTERES_ASCII) + N_CARACTERES_ASCII) % N_CARACTERES_ASCII;
        if (*chave != k) printf("Chave equivalente: %d\n", *chave);
        *chaveDefinida = 1;

    } else if (op == 2){
        *chave = gerarChave();
        *chaveDefinida = 1;
        printf("Chave gerada: %d\n", *chave);
    } else{
        printf("Opcao invalida.\n");
    }
}

// Retorna 1 se ha chave definida (pede para escolher se nao houver)
int garantirChave(int *chave, int *chaveDefinida){
    if (!*chaveDefinida){
        printf("\nNenhuma chave foi escolhida ainda. Escolha uma agora:\n");
        escolherChave(chave, chaveDefinida);
    }
    return *chaveDefinida;
}

// Menu da criptografacao do texto escolhido
void menuCriptografar(int *chave, int *chaveDefinida){
    char entrada[TAM_NOME], saida[TAM_NOME];

    printf("\n--- Criptografar arquivo ---\n");
    printf("Arquivo de entrada: ");
    lerLinha(entrada, sizeof entrada);
    if (entrada[0] == '\0'){
        printf("Nome de arquivo vazio.\n");
        return;
    }

    if (!garantirChave(chave, chaveDefinida)){
        printf("Operacao cancelada: sem chave.\n");
        return;
    }

    lerNomeArquivo("Arquivo de saida", "saida.txt", saida, sizeof saida);
    if (criptografar(entrada, saida, *chave) == 0){
        printf("\nResultado gravado em '%s'.\n", saida);
    } else{
        printf("\nErro ao abrir os arquivos.\n");
    }
}

// Menu da descriptografacao do texto escolhido
void menuDescriptografar(int *chave, int *chaveDefinida){
    char entrada[TAM_NOME], saida[TAM_NOME];

    printf("\n--- Descriptografar arquivo ---\n");
    lerNomeArquivo("Arquivo de entrada", "saida.txt", entrada, sizeof entrada);

    if (!garantirChave(chave, chaveDefinida)){
        printf("Operacao cancelada: sem chave.\n");
        return;
    }

    lerNomeArquivo("Arquivo de saida", "descriptografado.txt", saida, sizeof saida);
    if (descriptografar(entrada, saida, *chave) == 0){
        printf("\nResultado gravado em '%s'.\n", saida);
    } else{
        printf("\nErro ao abrir os arquivos.\n");
    }
}

// Menu da criptoanalise (analise de frequencia)
void menuCriptoanalise(int chave, int chaveDefinida){
    char entrada[TAM_NOME];

    printf("\n--- Criptoanalise (Analise de Frequencia) ---\n");
    lerNomeArquivo("Arquivo criptografado", "saida.txt", entrada, sizeof entrada);

    if (!chaveDefinida){
        printf("Aviso: nenhuma chave foi definida ainda (chave atual = 0).\n");
    }

    ocorrencias(entrada, chave);
}

// Menu Principal
void menuCesar(void){
    int chave = 0;
    int chaveDefinida = 0;
    int opcao;

    do{
        printf("\n==============================\n");
        printf("       CIFRA DE CESAR\n");
        if (chaveDefinida)
            printf("  Chave atual: %d\n", chave);
        else
            printf("  Chave atual: (nao definida)\n");
        printf("==============================\n");
        printf("1) Escolher a chave\n");
        printf("2) Criptografar arquivo\n");
        printf("3) Descriptografar arquivo\n");
        printf("4) Criptoanalise (descobrir chave)\n");
        printf("0) Sair\n");

        if (!lerInteiro("Opcao: ", &opcao)) opcao = -1;

        switch (opcao){
            case 1: escolherChave(&chave, &chaveDefinida); break;
            case 2: menuCriptografar(&chave, &chaveDefinida); break;
            case 3: menuDescriptografar(&chave, &chaveDefinida); break;
            case 4: menuCriptoanalise(chave, chaveDefinida); break;
            case 0: printf("Encerrando...\n"); break;
            default: printf("Opcao invalida.\n");
        }
    } while (opcao != 0);
}