#include <stdio.h>

#include "partita.h"
#include "tipi.h"

bool game_over(Partita *p) {
    /* TODO:
     * [X] Mostrare il GAME OVER quando la partita viene persa, sia perché non è rimasto nessun naufrago sia perché è scaduto il limite dei giorni
    */

    if (p->giorno < 30) return false;
    if (p->squadra.numero_naufraghi > 0) return false;

    printf("GAME OVER\n");

    return true;
}
