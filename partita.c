#include <stdio.h>

#include "partita.h"

#include "risorse.h"
#include "tipi.h"
#include "naufraghi.h"

bool inizializza_partita(Partita *p) {
    /* TODO
     * [X] Impostare giorno iniziale e stato PARTITA_IN_CORSO
     * [X] Inizializza tentativi
     * [ ] Inizializza segreto faro
     * [X] Inizializza:
     *      [X] squadra
     *      [X] magazzino
     *      [X] attrezzi
     *      [X] oggetti del faro
     * [X] Aggiungere i naufraghi iniziali previsti dal regolamento.
    */

    if (p == NULL) return false;
    inizializza_squadra(&p->squadra);
    p->giorno = 1;
    p->tentativi = 0;
    for (int i = 0; i < 4; i++) {
        p->numeri[i] = 0;
    }
    p->stato_partita = PARTITA_IN_CORSO;
    p->sorgente_scoperta = false;
    // TODO: Inizializza segreto faro ma quello di NICOLA

    inizializza_magazzino(&p->magazzino);
    inizializza_attrezzi(&p->attrezzi);
    inizializza_oggetti_faro(&p->oggetti_faro);

    for (int i = 0; i < 4; i++) {
        if (!aggiungi_naufrago(&p->squadra, 10)) return false;
    }

    return true;
}

bool game_over(Partita *p) {
    /* TODO:
     * [X] Mostrare il GAME OVER quando la partita viene persa, sia perché non è rimasto nessun naufrago sia perché è scaduto il limite dei giorni
    */

    if (p == NULL) return false;
    if (p->stato_partita != PARTITA_IN_CORSO) {
        return p->stato_partita == PARTITA_PERSA;
    }
    if (p->giorno < 30 && p->squadra.numero_naufraghi > 0) return false;

    p->stato_partita = PARTITA_PERSA;
    printf("GAME OVER\n");

    return true;
}
