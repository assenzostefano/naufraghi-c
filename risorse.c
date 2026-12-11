#include "risorse.h"

#include <stddef.h>
#include <stdio.h>

/* GESTIONE MAGAZZINO
 * Inizializzazione magazzino (da chiamare a inizio partita)
 * Aggiunta cibo, acqua, legna, corda
 * Consumo cibo, acqua, legna, corda
 * Visualizzazione magazzino, sia per dev sia per utente
*/

bool inizializza_magazzino(Magazzino *p) {
    if (p == NULL) return false;

    p->cibo = 0;
    p->acqua = 0;
    p->legna = 0;
    p->corda = 0;

    return true;
}

bool aggiungi_cibo(Magazzino *p, const int quantita) {
    if (quantita > 0 && p != NULL) {
        p->cibo += quantita;
        return true;
    }

    return false;
}

bool aggiungi_acqua(Magazzino *p, const int quantita) {
    if (quantita > 0 && p != NULL) {
        p->acqua += quantita;
        return true;
    }

    return false;
}

bool aggiungi_legna(Magazzino *p, const int quantita) {
    if (quantita > 0 && p != NULL) {
        p->legna += quantita;
        return true;
    }

    return false;
}

bool aggiungi_corda(Magazzino *p, const int quantita) {
    if (quantita > 0 && p != NULL) {
        p->corda += quantita;
        return true;
    }

    return false;
}

bool consuma_cibo(Magazzino *p, const int quantita) {
    if (quantita > 0 && p != NULL) {
        if (p->cibo >= quantita) {
            p->cibo -= quantita;
            return true;
        }
    }

    return false;
}

bool consuma_acqua(Magazzino *p, const int quantita) {
    if (quantita > 0 && p != NULL) {
        if (p->acqua >= quantita) {
            p->acqua -= quantita;
            return true;
        }
    }

    return false;
}

bool consuma_legna(Magazzino *p, const int quantita) {
    if (quantita > 0 && p != NULL) {
        if (p->legna >= quantita) {
            p->legna -= quantita;
            return true;
        }
    }

    return false;
}

bool consuma_corda(Magazzino *p, const int quantita) {
    if (quantita > 0 && p != NULL) {
        if (p->corda >= quantita) {
            p->corda -= quantita;
            return true;
        }
    }

    return false;
}

bool mostraMagazzino(const Magazzino *p) { // thanks Nicola
    if (p == NULL) return false;

    printf("=== CONTENUTO MAGAZZINO ===\n");
    printf("Cibo:  %d\n", p->cibo);
    printf("Acqua: %d\n", p->acqua);
    printf("Legna: %d\n", p->legna);
    printf("Corda: %d\n", p->corda);
    printf("===========================\n");

    return true;
}

/* GESTIONE ATTREZZI
 * Inizializzazione magazzino (da chiamare a inizio partita)
 * Aggiunta infuso_erbe, rete pesci, cisterna
 * Consumo infuso_erbe
 * Visualizzazione attrezzi, sia per dev sia per utente
*/

bool inizializza_attrezzi(Attrezzi *a) {
    if (a == NULL) return false;

    a->infuso_erbe = 0;
    a->rete_pesci = false;
    a->cisterna = false;

    return true;
}

bool aggiungi_infuso_erbe(Attrezzi *a) {
    if (a == NULL) return false;

    a->infuso_erbe++;

    return true;
}

bool aggiungi_rete_pesci(Attrezzi *a) {
    if (a == NULL) return false;

    if (a->rete_pesci != true) {
        a->rete_pesci = true;
    }

    return true;
}

bool aggiungi_cisterna(Attrezzi *a) {
    if (a == NULL) return false;

    if (a->cisterna != true) {
        a->cisterna = true;
    }

    return true;
}

const Attrezzi *mostraAttrezzi_dev(const Attrezzi *a) {
    if (a == NULL) return &(Attrezzi){0};

    return a;
}

bool mostraAttrezzi_user(const Attrezzi *a) { // thanks Nicola
    if (a == NULL) return false;

    printf("=== CONTENUTO ATTREZZI ===\n");
    printf("Infuso erbe:  %d\n", a->infuso_erbe);
    printf("Rete pesci: %s\n", (a->rete_pesci == true) ? "SI" : "NO");
    printf("Cisterna: %s\n", (a->cisterna == true) ? "SI" : "NO");
    printf("===========================\n");

    return true;
}

/* GESTIONE OGGETTI FARO
 * Inizializzazione Oggetti faro (da chiamare a inizio partita)
 * Aggiunta olio lampada, lente faro, chiave faro
 * Visualizzazione oggetti faro, sia per dev sia per utente
*/

bool inizializza_oggetti_faro(Oggetti_Faro *o) {
    if (o == NULL) return false;

    o->olio_lampada = false;
    o->lente_faro = false;
    o->chiave_faro = false;

    return true;
}

bool aggiungi_olio_lampada(Oggetti_Faro *o) {
    if (o == NULL) return false;

    if (o->olio_lampada != true) {
        o->olio_lampada = true;
    }

    return true;
}

bool aggiungi_lente_faro(Oggetti_Faro *o) {
    if (o == NULL) return false;

    if (o->lente_faro != true) {
        o->lente_faro = true;
    }

    return true;
}

bool aggiungi_chiave_faro(Oggetti_Faro *o) {
    if (o == NULL) return false;

    if (o->chiave_faro != true) {
        o->chiave_faro = true;
    }

    return true;
}

const Oggetti_Faro *mostraOggettiFaro_dev(const Oggetti_Faro *o) {
    if (o == NULL) return &(Oggetti_Faro){0};

    return o;
}

bool mostraOggettiFaro_user(const Oggetti_Faro *o) { // thanks Nicola
    if (o == NULL) return false;

    printf("=== CONTENUTO OGGETTI FARO ===\n");
    printf("Olio lampada: %s\n", (o->olio_lampada == true) ? "SI" : "NO");
    printf("Lente faro: %s\n", (o->lente_faro == true) ? "SI" : "NO");
    printf("Chiave faro: %s\n", (o->chiave_faro == true) ? "SI" : "NO");
    printf("===========================\n");

    return true;
}