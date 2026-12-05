#ifndef FORCA_BRUTA_H
#define FORCA_BRUTA_H

#include <stddef.h>

long forca_bruta_search(const char *texto, size_t n,
                        const char *padrao, size_t m,
                        size_t *ocorrencias);

#endif