#include "giornata.h"
#include "naufraghi.h"

#include <stddef.h>
#include <stdlib.h>

bool fase_sera(Partita *p) {
    if (p == NULL) {
        return false;
    }

    if (p->stato_partita != PARTITA_IN_CORSO) {
        return false;
    }

    if (p->squadra.numero_naufraghi == 0) { // verificare se la squadra è vuota
        p->stato_partita = PARTITA_PERSA;
        return true;
    }

    /*
     * gestire il consumo della squadra, passando magazzino, squadra e attrezzi alla funzione che hai già fatto
     * applicare gli effetti serali degli attrezzi
    */
    bool consumo_squadra = gestisci_consumo_squadra(&p->magazzino, &p->squadra, &p->attrezzi);

    if (consumo_squadra == false) {
        return false;
    }

    if (p->squadra.numero_naufraghi == 0) {
        p->stato_partita = PARTITA_PERSA;
        return true;
    }

    if (p->giorno == 30) { // verificare se è terminato il giorno 30
        p->stato_partita = PARTITA_PERSA;
        return true;
    }

    p->giorno++; // se la partita continua, avanzare il giorno

    return true;
}

bool scelta_naufrago(Squadra *s) {

    // TODO
    return true;
}

bool gestisci_spedizione(Squadra *s) {
    if (s == NULL) {
        return NULL;
    }

    /* TODO:
     * [] chiede al giocatore quale scegliere;
     * [] restituisce il naufrago selezionato, oppure indica che non è stato possibile scegliere (per esempio, nessuno è idoneo o l’input non è valido).
    */


}