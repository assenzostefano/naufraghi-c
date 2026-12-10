/**
 * @file dado.c
 * @brief Implementazione delle funzioni dichiarate in dado.h.
 */

#include "dado.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void inizializzaDado(void) {
    srand((unsigned int)time(NULL));
}

void stampaDado(int n) {//stampa 2 = **, 3 = *** ,..
    for (int i = 0; i <= n; i++) {
        printf("%c", '*');
    }
    printf("\n");
}

int tiraDado(int max) { // da zero a max
    int res = rand() % max;
    return res + 1;
}