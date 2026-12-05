#include "bm_horspool.h"

static void preprocessar_bad_char(const char *padrao, size_t m, size_t shift[ALPHABET_SIZE]) {
    for (size_t i = 0; i < ALPHABET_SIZE; i++) {
        shift[i] = m;
    }
    // Preenche ate m - 2 para que o ultimo caractere do padrao nao zere o salto
    for (size_t i = 0; i < m - 1; i++) {
        shift[(unsigned char)padrao[i]] = m - 1 - i;
    }
}

long bm_horspool_search(const char *texto, size_t n, const char *padrao, size_t m, size_t *ocorrencias) {
    *ocorrencias = 0;
    long primeira_ocorrencia = -1;

    if (m == 0 || n == 0 || m > n) {
        return -1;
    }

    size_t shift[ALPHABET_SIZE];
    preprocessar_bad_char(padrao, m, shift);

    size_t i = 0; // Posicao atual da janela no texto
    while (i <= n - m) {
        size_t j = m - 1;

        // Comparacao da direita para a esquerda
        while (padrao[j] == texto[i + j]) {
            if (j == 0) {
                if (primeira_ocorrencia == -1) {
                    primeira_ocorrencia = (long)i;
                }
                (*ocorrencias)++;
                break;
            }
            j--;
        }

        // Salto baseado no ultimo caractere da janela atual do texto
        i += shift[(unsigned char)texto[i + m - 1]];
    }

    return primeira_ocorrencia;
}