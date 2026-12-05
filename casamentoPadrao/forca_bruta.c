#include "forca_bruta.h"

long forca_bruta_search(const char *texto, size_t n, const char *padrao,
                        size_t m, size_t *ocorrencias) {
    long primeira = -1;
    *ocorrencias = 0;

    if (m == 0 || m > n) {
        return -1;
    }

    for (size_t inicio = 0; inicio <= n - m; inicio++) {
        size_t j = 0;

        while (j < m && texto[inicio + j] == padrao[j]) {
            j++;
        }

        if (j == m) {
            if (*ocorrencias == 0) {
                primeira = (long)inicio;
            }
            (*ocorrencias)++;
        }
    }

    return primeira;
}