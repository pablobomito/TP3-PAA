#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "./criptografia/gerenciarMenu.h"

int main(void) {
    srand((unsigned)time(NULL));
    menu();
    return 0;
}

/*

gcc main.c criptografia/criptografia.c criptografia/gerenciarMenu.c -o p

*/