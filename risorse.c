#include "risorse.h"

#include <stddef.h>
#include <stdio.h>

/* GESTIONE MAGAZZINO
 * Inizializzazione magazzino (da chiamare a inizio partita)
 * Aggiunta cibo, acqua, legna, corda, infuso erbe
 * Consumo cibo, acqua, legna, corda, infuso erbe
 * Visualizzazione magazzino, sia per dev sia per utente
*/

bool inizializza_magazzino(Magazzino *p) {
    if (p == NULL) return false;

    p->cibo = 0;
    p->acqua = 0;
    p->legna = 0;
    p->corda = 0;
    p->infusi_erbe = 0;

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

bool costruisci_corda(Magazzino *m) {
    if (m == NULL || m->legna < 2) return false;
    return consuma_legna(m, 2) && aggiungi_corda(m, 1);
}

bool prepara_infuso(Magazzino *m) {
    if (m == NULL || m->cibo < 2) return false;
    return consuma_cibo(m, 2) && aggiungi_infuso_erbe(m, 1);
}

bool aggiungi_infuso_erbe(Magazzino *p, int quantita) {
    if (p == NULL || quantita <= 0) return false;
    p->infusi_erbe += quantita;
    return true;
}

bool consuma_infuso_erbe(Magazzino *p, int quantita) {
    if (p == NULL || quantita <= 0 || p->infusi_erbe < quantita) return false;
    p->infusi_erbe -= quantita;
    return true;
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
    printf("Infusi di erbe: %d\n", p->infusi_erbe);
    printf("===========================\n");

    return true;
}

/* GESTIONE ATTREZZI
 * Inizializzazione magazzino (da chiamare a inizio partita)
 * Aggiunta rete pesci, cisterna
 * Visualizzazione attrezzi, sia per dev sia per utente
*/

bool inizializza_attrezzi(Attrezzi *a) {
    if (a == NULL) return false;

    a->rete_pesci = false;
    a->cisterna = false;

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
    printf("Rete pesci: %s\n", (a->rete_pesci == true) ? "SI" : "NO");
    printf("Cisterna: %s\n", (a->cisterna == true) ? "SI" : "NO");
    printf("===========================\n");

    return true;
}

bool costruisci_rete_pesci(Magazzino *m, Attrezzi *a) {
    if (m == NULL || a == NULL || a->rete_pesci || m->legna < 2 || m->corda < 2) return false;

    if (!consuma_legna(m, 2) || !consuma_corda(m, 2)) return false;
    return aggiungi_rete_pesci(a);
}

bool costruisci_cisterna(Magazzino *m, Attrezzi *a) {
    if (m == NULL || a == NULL || a->cisterna || m->legna < 4 || m->corda < 1) return false;

    if (!consuma_legna(m, 4) || !consuma_corda(m, 1)) return false;
    return aggiungi_cisterna(a);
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
