#include "naufraghi.h"
#include "magazzino.h"

#include <stddef.h>
#include <stdlib.h>

void inizializza_squadra(Squadra *p) {
    if (p != NULL) {
        p->testa = NULL;
        p->coda = NULL;
        p->numero_naufraghi = 0;
        p->prossimo_naufrago = 1;
    }
}

bool aggiungi_naufrago(Squadra *s, int salute) {
    if (s == NULL) {
        return false;
    }

    if (salute > 10 || salute < 0) {
        return false;
    }

    Naufrago *n = malloc(sizeof(Naufrago));
    if (n == NULL) {
        return false;
    }

    n->identificativo = s->prossimo_naufrago;
    n->salute = salute;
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

bool rimuovi_naufrago(Squadra *s, int identificativo) {
    if (s == NULL || s->testa == NULL) {
        // s == NULL (Non abbiamo una squadra valida), s->testa == NULL (La squadra esiste ma non ci sono naufraghi)
        return false;
    }

    Naufrago *corrente = s->testa; // Naufrago che stiamo controllando
    Naufrago *precedente = NULL; // Naufrago precedente a quello corrente

    while (corrente != NULL && corrente->identificativo != identificativo) {
        precedente = corrente; // Salva posizione attuale come precedente
        corrente = corrente->next; // Sposta corrente al prossimo naufrago
    }

    if (corrente == NULL) { // Controlla se siamo a fine lista, quindi non è stato trovato
        return false;
    }

    if (precedente == NULL) { // Se V allora elimina il primo naufrago
        s->testa = corrente->next; // Aggiorna la testa puntandola al successivo corrente
    } else {
        precedente->next = corrente->next; // Collega il naufrago precedente direttamente al successivo di quello che vogliamo eliminare.
    }

    if (corrente == s->coda) { // Se V allora elimina l'ultimo naufrago
        s->coda = precedente; // // Aggiorna la coda puntandola al precedente corrente
    }

    free(corrente);
    s->numero_naufraghi -= 1;

    return true;
}

static bool consuma_risorse_naufrago(Magazzino *p, Naufrago *n) { // PRIVATE
    bool cibo = consuma_cibo(p, 1);

    if (cibo == false) {
        n->salute -= 2;
    }

    bool acqua = consuma_acqua(p, 1);
    if (acqua == false) {
        n->salute -= 2;
    }

    if (n->salute < 0) {
        n->salute = 0;
    }
    if (n->salute == 0) {
        return false; // DEAD
    }

    return true; // VIVO
}

bool gestisci_consumo_squadra(Magazzino *p, Squadra *s, Attrezzi *a) {
    if (p == NULL) {
        return false;
    }

    if (s == NULL) {
        return false;
    }

    if (a == NULL) {
        return false;
    }

    Naufrago *corrente = s->testa;

    while (corrente != NULL) {
        Naufrago *successivo = corrente->next;
        bool consumo = consuma_risorse_naufrago(p, corrente);

        if (!consumo) {
            bool rimozione = rimuovi_naufrago(s, corrente->identificativo);
            if (!rimozione) {
                return false;
            }
        }

        corrente = successivo;
    }

    if (a->rete_pesci == 1) {
        aggiungi_cibo(p, 1);
    }

    if (a->cisterna == 1) {
        aggiungi_acqua(p, 1);
    }

    return true;
}

Candidato * lista_naufraghi_spedizione(Squadra *s) {
    if (s == NULL) {
        return NULL;
    }

    Candidato *testa = NULL;
    Candidato *coda = NULL;
    Naufrago *corrente = s->testa;

    while (corrente != NULL) {
        Naufrago *successivo = corrente->next;
        if (corrente->salute >= 3) {
            Candidato *nuovo = malloc(sizeof *nuovo);
            if (nuovo == NULL) {
                while (testa != NULL) {
                    Candidato *ca_successivo = testa->next;
                    free(testa);
                    testa = ca_successivo;
                }
                return NULL;
            }
            nuovo->next = NULL;
            nuovo->naufrago = corrente;

            if (testa == NULL) {
                testa = nuovo;
                coda = nuovo;
            } else {
                coda->next = nuovo;
                coda = nuovo;
            }
        }
        corrente = successivo;
    }

    return testa;
}