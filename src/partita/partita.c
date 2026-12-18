/**
 * @file partita.c
 * @brief Gestione partita
*/

#include "partita.h"

#include "../risorse/risorse.h"
#include "../comune/tipi.h"
#include "../naufraghi/naufraghi.h"

#include <stddef.h>

bool inizializza_partita(Partita *p) {
    if (p == NULL) return false;

    inizializza_squadra(&p->squadra);
    p->giorno = 1;
    p->tentativi = 0;
    for (int i = 0; i < 4; i++) {
        p->numeri[i] = 0;
    }
    p->stato_partita = PARTITA_IN_CORSO;
    p->sorgente_scoperta = false;
    if (!inizializza_magazzino(&p->magazzino)) return false;
    if (!inizializza_attrezzi(&p->attrezzi)) return false;
    if (!inizializza_oggetti_faro(&p->oggetti_faro)) return false;
    genera_mappa(p->mappa);

    for (int i = 0; i < 4; i++) {
        if (!aggiungi_naufrago(&p->squadra, 10)) {
            libera_squadra(&p->squadra);
            return false;
        }
    }

    return true;
}

bool game_over(Partita *p) {
    if (p == NULL) return false;
    if (p->stato_partita != PARTITA_IN_CORSO) {
        return p->stato_partita == PARTITA_PERSA;
    }

    if (p->squadra.testa != NULL && p->squadra.numero_naufraghi > 0 && p->giorno <= 30) return false;

    p->stato_partita = PARTITA_PERSA;
    return true;
}
