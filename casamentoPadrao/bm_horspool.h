#ifndef BM_HORSPOOL_H
#define BM_HORSPOOL_H

#include <stddef.h>

#define ALPHABET_SIZE 256


long bm_horspool_search(const char *texto, size_t n, const char *padrao, size_t m, size_t *ocorrencias);

#endif