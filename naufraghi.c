#include "naufraghi.h"

#include <stddef.h>

void inizializza_squadra(Squadra *p) {
    if (p != NULL) {
        p->testa = NULL;
        p->coda = NULL;
        p->numero_naufraghi = 0;
        p->prossimo_naufrago = 1;
    }
}

bool aggiungi_naufrago(Squadra *s, Naufrago *n) {
    if (s != NULL && n != NULL) {
        n->identificativo = s->prossimo_naufrago;
        if (s->prossimo_naufrago <= 4) {
            n->salute = 10;
        } else {
            n->salute = 6;
        }
        n->next = NULL;

        if (s->testa == NULL) {
            s->testa = n;
            s->coda = n;
        } else {
            s->coda->next = n;
            s->coda = n;
        }

        s->numero_naufraghi += 1;
        s->prossimo_naufrago += 1;

        return true;
    }
    return false;
}