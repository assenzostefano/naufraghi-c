/**
* @file input.c
 * @brief Gestione input utente
*/

#include "input.h"

#include <stdio.h>

int leggi_intero(void) {
    int input;
    int risultato = scanf("%d", &input);

    if (risultato == 1) return input;
    if (risultato == EOF) return -1;

    int carattere;
    while ((carattere = getchar()) != '\n' && carattere != EOF) {
    }

    return 0;
}
