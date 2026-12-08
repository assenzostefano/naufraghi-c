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

void stampaDado(int n) {
    for (int i = 0; i < n; i++) {
        printf("%c", '*');
    }
    printf("\n");
}

int tiraDado(int max) {
    int res = rand() % max;
    stampaDado(res);
    return res;
}