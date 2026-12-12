#include "dado.h"

#include <stdlib.h>
#include <time.h>

/* Versione condivisa, adattata dal file Dado.c del branch nicola. */
void inizializzaDado(void) {
    srand((unsigned int)time(NULL));
}

int tiraDado(int max) {
    if (max <= 0) return 0;

    const unsigned int intervallo = (unsigned int)RAND_MAX + 1U;
    const unsigned int limite = intervallo - intervallo % (unsigned int)max;
    unsigned int valore;
    do {
        valore = (unsigned int)rand();
    } while (valore >= limite);

    return (int)(valore % (unsigned int)max) + 1;
}
