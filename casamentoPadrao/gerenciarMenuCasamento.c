#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "gerenciarMenuCasamento.h"
#include "bm_horspool.h"
// #include "segundo_algoritmo.h" // Descomente quando o colega entregar

static void lerLinha(char *string, int tamanho) {
    if (fgets(string, tamanho, stdin) == NULL) {
        string[0] = '\0';
        return;
    }
    string[strcspn(string, "\r\n")] = '\0';
}

static int lerInteiro(const char *prompt, int *valor) {
    char linha[64];
    printf("%s", prompt);
    lerLinha(linha, sizeof linha);
    return sscanf(linha, "%d", valor) == 1;
}

static char *lerArquivoTexto(const char *caminho, size_t *tamanhoOut) {
    FILE *fp = fopen(caminho, "rb");
    if (!fp) {
        perror("Erro ao abrir o arquivo");
        return NULL;
    }

    fseek(fp, 0, SEEK_END);
    long tamanho = ftell(fp);
    rewind(fp);

    if (tamanho < 0) {
        fclose(fp);
        return NULL;
    }

    char *buffer = (char *)malloc((size_t)tamanho + 1);
    if (!buffer) {
        fprintf(stderr, "Erro de alocacao de memoria.\n");
        fclose(fp);
        return NULL;
    }

    size_t lidos = fread(buffer, 1, (size_t)tamanho, fp);
    buffer[lidos] = '\0';
    *tamanhoOut = lidos;

    fclose(fp);
    return buffer;
}

static double calcularTempoMs(struct timespec inicio, struct timespec fim) {
    double seg = (double)(fim.tv_sec - inicio.tv_sec);
    double nseg = (double)(fim.tv_nsec - inicio.tv_nsec);
    return (seg * 1000.0) + (nseg / 1e6);
}

static void executarBuscaArquivo(void) {
    char nomeArquivo[512];
    char padrao[1024];

    printf("\n--- Busca Exata em Arquivo ---\n");
    printf("Arquivo de texto: ");
    lerLinha(nomeArquivo, sizeof nomeArquivo);
    if (nomeArquivo[0] == '\0') {
        printf("Nome de arquivo vazio.\n");
        return;
    }

    printf("Padrao a ser buscado: ");
    lerLinha(padrao, sizeof padrao);
    if (padrao[0] == '\0') {
        printf("Padrao vazio.\n");
        return;
    }

    size_t n = 0;
    char *texto = lerArquivoTexto(nomeArquivo, &n);
    if (!texto) return;

    size_t m = strlen(padrao);
    size_t ocorrenciasBMH = 0;
    struct timespec ini, fim;

    // Medicao estrita do casamento exato (leitura do arquivo fica de fora)
    clock_gettime(CLOCK_MONOTONIC, &ini);
    long posBMH = bm_horspool_search(texto, n, padrao, m, &ocorrenciasBMH);
    clock_gettime(CLOCK_MONOTONIC, &fim);
    double tempoBMH = calcularTempoMs(ini, fim);

    printf("\n[Boyer-Moore-Horspool]\n");
    printf("  Tamanho do texto (n): %zu | Tamanho do padrao (m): %zu\n", n, m);
    printf("  Ocorrencias: %zu | Primeira posicao: %ld | Tempo: %.6f ms\n",
           ocorrenciasBMH, posBMH, tempoBMH);

    /*
    // Espaco para a chamada do segundo algoritmo da dupla:
    size_t ocorrenciasAlg2 = 0;
    clock_gettime(CLOCK_MONOTONIC, &ini);
    long posAlg2 = segundo_algoritmo_search(texto, n, padrao, m, &ocorrenciasAlg2);
    clock_gettime(CLOCK_MONOTONIC, &fim);
    double tempoAlg2 = calcularTempoMs(ini, fim);
    */

    free(texto);
}

void menuCasamento(void) {
    int opcao;

    do {
        printf("\n==============================\n");
        printf("     CASAMENTO DE PADROES\n");
        printf("==============================\n");
        printf("1) Buscar padrao em arquivo\n");
        printf("2) Gerar CSV de benchmark (graficos)\n");
        printf("0) Voltar ao menu principal\n");

        if (!lerInteiro("Opcao: ", &opcao)) opcao = -1;

        switch (opcao) {
            case 1:
                executarBuscaArquivo();
                break;
            case 2:
                // Chame aqui a funcao executar_benchmark() que gera o CSV
                printf("Executando testes de benchmark...\n");
                break;
            case 0:
                printf("Voltando...\n");
                break;
            default:
                printf("Opcao invalida.\n");
        }
    } while (opcao != 0);
}