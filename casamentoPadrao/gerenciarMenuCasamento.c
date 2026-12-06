#ifdef _WIN32
    #include <windows.h>
    typedef LARGE_INTEGER TempoPontual;
    static void marcarTempo(TempoPontual *t) {
        QueryPerformanceCounter(t);
    }
    static double calcularTempoMs(TempoPontual inicio, TempoPontual fim) {
        LARGE_INTEGER freq;
        QueryPerformanceFrequency(&freq);
        return ((double)(fim.QuadPart - inicio.QuadPart) * 1000.0) / (double)freq.QuadPart;
    }
#else
    #define _POSIX_C_SOURCE 199309L
    #include <time.h>
    typedef struct timespec TempoPontual;
    static void marcarTempo(TempoPontual *t) {
        clock_gettime(CLOCK_MONOTONIC, t);
    }
    static double calcularTempoMs(TempoPontual inicio, TempoPontual fim) {
        double seg = (double)(fim.tv_sec - inicio.tv_sec);
        double nseg = (double)(fim.tv_nsec - inicio.tv_nsec);
        return (seg * 1000.0) + (nseg / 1e6);
    }
#endif

#include "gerenciarMenuCasamento.h"
#include "bm_horspool.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "gerenciarMenuCasamento.h"
#include "bm_horspool.h"
#include "forca_bruta.h"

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
    TempoPontual ini, fim;

    // Medicao estrita do casamento exato (leitura do arquivo fica de fora)

    marcarTempo(&ini);
    long posBMH = bm_horspool_search(texto, n, padrao, m, &ocorrenciasBMH);
    marcarTempo(&fim);
    double tempoBMH = calcularTempoMs(ini, fim);

    printf("\n[Boyer-Moore-Horspool]\n");
    printf("  Tamanho do texto (n): %lu | Tamanho do padrao (m): %lu\n", (unsigned long)n, (unsigned long)m);
    printf("  Ocorrencias: %lu | Primeira posicao: %ld | Tempo: %.6f ms\n",
           (unsigned long)ocorrenciasBMH, posBMH, tempoBMH);

    size_t ocorrenciasFB = 0;
    marcarTempo(&ini);
    long posFB = forca_bruta_search(texto, n, padrao, m, &ocorrenciasFB);
    marcarTempo(&fim);
    double tempoFB = calcularTempoMs(ini, fim);

    printf("\n[Forca Bruta]\n");
    printf("  Tamanho do texto (n): %lu | Tamanho do padrao (m): %lu\n", (unsigned long)n, (unsigned long)m);
    printf("  Ocorrencias: %lu | Primeira posicao: %ld | Tempo: %.6f ms\n",
           (unsigned long)ocorrenciasFB, posFB, tempoFB);

    free(texto);
}

typedef long (*FuncaoBusca)(const char *, size_t, const char *, size_t, size_t *);

static double medirBusca(FuncaoBusca busca, const char *texto, size_t n,
                         const char *padrao, size_t m, long *pos, size_t *total) {
    TempoPontual ini, fim;
    marcarTempo(&ini);
    *pos = busca(texto, n, padrao, m, total);
    marcarTempo(&fim);
    return calcularTempoMs(ini, fim);
}

static void executarBenchmark(void) {
    const size_t tamanhos[] = {100000, 250000, 500000, 1000000, 2000000};
    const size_t quantidade = sizeof tamanhos / sizeof tamanhos[0];
    const size_t maior = tamanhos[quantidade - 1];
    const int repeticoes = 10;
    const char padrao[] = "ALGORITMO";
    const size_t m = sizeof padrao - 1;
    const char trecho[] = "ESTUDO DE CASAMENTO DE PADROES EM TEXTO. ";

    char *texto = malloc(maior + 1);
    if (!texto) {
        fprintf(stderr, "Erro de alocacao de memoria.\n");
        return;
    }
    for (size_t i = 0; i < maior; i++) {
        texto[i] = trecho[i % (sizeof trecho - 1)];
    }
    texto[maior] = '\0';
    // Uma ocorrencia por bloco de 10000 caracteres.
    for (size_t i = 0; i + m <= maior; i += 10000) {
        memcpy(texto + i, padrao, m);
    }

    FILE *csv = fopen("resultados_benchmark.tmp", "w");
    if (!csv) {
        perror("Erro ao criar CSV");
        free(texto);
        return;
    }

    int ok = fprintf(csv, "tamanho_texto,tamanho_padrao,tempo_bmh_ms,tempo_alg2_ms\n") >= 0;
    for (size_t i = 0; i < quantidade && ok; i++) {
        size_t n = tamanhos[i];
        double somaBMH = 0, somaFB = 0;
        for (int r = 0; r < repeticoes; r++) {
            long posBMH, posFB;
            size_t totalBMH, totalFB;
            // Alterna a ordem para cada algoritmo ser o primeiro em metade dos testes.
            if (r % 2 == 0) {
                somaBMH += medirBusca(bm_horspool_search, texto, n, padrao, m, &posBMH, &totalBMH);
                somaFB += medirBusca(forca_bruta_search, texto, n, padrao, m, &posFB, &totalFB);
            } else {
                somaFB += medirBusca(forca_bruta_search, texto, n, padrao, m, &posFB, &totalFB);
                somaBMH += medirBusca(bm_horspool_search, texto, n, padrao, m, &posBMH, &totalBMH);
            }
            if (posBMH != 0 || posFB != 0 || totalBMH != n / 10000 || totalFB != totalBMH) {
                fprintf(stderr, "Resultado inesperado para n = %lu.\n", (unsigned long)n);
                ok = 0;
                break;
            }
        }
        if (ok) {
            ok = fprintf(csv, "%lu,%lu,%.6f,%.6f\n", (unsigned long)n, (unsigned long)m,
                         somaBMH / repeticoes, somaFB / repeticoes) >= 0;
        }
    }
    free(texto);
    if (fclose(csv) != 0) ok = 0;
    if (!ok || rename("resultados_benchmark.tmp", "resultados_benchmark.csv") != 0) {
        remove("resultados_benchmark.tmp");
        fprintf(stderr, "Nao foi possivel concluir o CSV.\n");
        return;
    }
    puts("CSV gerado: resultados_benchmark.csv");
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
                executarBenchmark();
                break;
            case 0:
                printf("Voltando...\n");
                break;
            default:
                printf("Opcao invalida.\n");
        }
    } while (opcao != 0);
}