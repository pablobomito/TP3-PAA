#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "./criptografia/gerenciarMenu.h"
#include "./casamentoPadrao/gerenciarMenuCasamento.h"

static int lerOpcaoPrincipal(void) {
    char linha[64];
    int op;
    printf("Opcao: ");
    if (fgets(linha, sizeof linha, stdin) == NULL) return 0;
    if (sscanf(linha, "%d", &op) != 1) return -1;
    return op;
}

int main(void) {
    srand((unsigned)time(NULL));
    int opcao;

    do {
        printf("\n========================================\n");
        printf("   TP03 - PAA (Cadeias & Criptografia)\n");
        printf("========================================\n");
        printf("1) Tarefa A - Casamento Exato de Padroes\n");
        printf("2) Tarefa B - Criptografia (Cifra de Cesar)\n");
        printf("0) Sair\n");

        opcao = lerOpcaoPrincipal();

        switch (opcao) {
            case 1:
                menuCasamento();
                break;
            case 2:
                menu(); // Chama diretamente o menu da pasta criptografia/
                break;
            case 0:
                printf("Programa finalizado.\n");
                break;
            default:
                printf("Opcao invalida.\n");
        }
    } while (opcao != 0);

    return 0;
}