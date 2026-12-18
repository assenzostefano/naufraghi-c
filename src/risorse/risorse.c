/**
 * @file risorse.c
 * @brief Gestione risorse
*/

#include "risorse.h"

#include <limits.h>
#include <stddef.h>
#include <stdio.h>

/**
 * @brief Aggiunge o sottrae una quantità da un totale.
 *
 * Modifica il valore puntato da @p totale. L'operazione fallisce se il
 * puntatore è @c NULL, la quantità non è positiva, il totale è negativo,
 * l'aggiunta causerebbe un overflow oppure il totale non basta per la
 * sottrazione.
 *
 * @param[in, out] totale Valore da modificare.
 * @param[in] quantita Quantità positiva da aggiungere o sottrarre.
 * @param[in] aggiunta Se @c true aggiunge la quantità; se @c false la sottrae.
 * @retval true La modifica è stata applicata.
 * @retval false I parametri non sono validi o l'operazione non è possibile.
 *
 * @par Esempio
 * @code{.c}
 * int legna = 3;
 *
 * if (modifica_quantita(&legna, 2, false)) {
 *     printf("Legna rimasta: %d\n", legna);
 * }
 * @endcode
*/
static bool modifica_quantita(int *totale, int quantita, bool aggiunta) {
    if (totale == NULL || quantita <= 0 || *totale < 0) return false;

    if (aggiunta) {
        if (*totale > INT_MAX - quantita) return false;
        *totale += quantita;
    } else {
        if (*totale < quantita) return false;
        *totale -= quantita;
    }

    return true;
}

/**
 * @brief Imposta il valore di un flag booleano.
 *
 * Scrive @p valore nel flag indicato.
 *
 * @param[out] flag Flag da impostare.
 * @param[in] valore Valore da assegnare al flag.
 * @retval true Il flag è stato impostato.
 * @retval false @p flag è @c NULL.
 *
 * @par Esempio
 * @code{.c}
 * bool rete_pesci = false;
 *
 * imposta_flag(&rete_pesci, true);
 * @endcode
*/
static bool imposta_flag(bool *flag, bool valore) {
    if (flag == NULL) return false;
    *flag = valore;
    return true;
}

/* GESTIONE MAGAZZINO
 * Inizializzazione magazzino (da chiamare a inizio partita)
 * Aggiunta cibo, acqua, legna, corda, infuso erbe
 * Consumo cibo, acqua, legna, corda, infuso erbe
 * Visualizzazione magazzino, sia per dev sia per utente
*/

bool inizializza_magazzino(Magazzino *p) {
    if (p == NULL) return false;

    p->cibo = 8;
    p->acqua = 8;
    p->legna = 0;
    p->corda = 0;
    p->infusi_erbe = 0;

    return true;
}

bool aggiungi_cibo(Magazzino *p, const int quantita) {
    return p != NULL && modifica_quantita(&p->cibo, quantita, true);
}

bool aggiungi_acqua(Magazzino *p, const int quantita) {
    return p != NULL && modifica_quantita(&p->acqua, quantita, true);
}

bool aggiungi_legna(Magazzino *p, const int quantita) {
    return p != NULL && modifica_quantita(&p->legna, quantita, true);
}

bool aggiungi_corda(Magazzino *p, const int quantita) {
    return p != NULL && modifica_quantita(&p->corda, quantita, true);
}

bool costruisci_corda(Magazzino *m) {
    if (m == NULL) return false;
    int legna_iniziale = m->legna;
    if (!modifica_quantita(&m->legna, 2, false)) return false;
    if (!modifica_quantita(&m->corda, 1, true)) {
        m->legna = legna_iniziale;
        return false;
    }
    return true;
}

bool prepara_infuso(Magazzino *m) {
    if (m == NULL) return false;
    int cibo_iniziale = m->cibo;
    if (!modifica_quantita(&m->cibo, 2, false)) return false;
    if (!modifica_quantita(&m->infusi_erbe, 1, true)) {
        m->cibo = cibo_iniziale;
        return false;
    }
    return true;
}

bool aggiungi_infuso_erbe(Magazzino *p, int quantita) {
    return p != NULL && modifica_quantita(&p->infusi_erbe, quantita, true);
}

bool consuma_infuso_erbe(Magazzino *p, int quantita) {
    return p != NULL && modifica_quantita(&p->infusi_erbe, quantita, false);
}

bool consuma_cibo(Magazzino *p, const int quantita) {
    return p != NULL && modifica_quantita(&p->cibo, quantita, false);
}

bool consuma_acqua(Magazzino *p, const int quantita) {
    return p != NULL && modifica_quantita(&p->acqua, quantita, false);
}

bool consuma_legna(Magazzino *p, const int quantita) {
    return p != NULL && modifica_quantita(&p->legna, quantita, false);
}

bool consuma_corda(Magazzino *p, const int quantita) {
    return p != NULL && modifica_quantita(&p->corda, quantita, false);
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
    return a != NULL && imposta_flag(&a->rete_pesci, true);
}

bool aggiungi_cisterna(Attrezzi *a) {
    return a != NULL && imposta_flag(&a->cisterna, true);
}

const Attrezzi *mostraAttrezzi_dev(const Attrezzi *a) {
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
    if (m == NULL || a == NULL || a->rete_pesci) return false;
    int legna_iniziale = m->legna;
    if (!modifica_quantita(&m->legna, 2, false)) return false;
    if (!modifica_quantita(&m->corda, 2, false)) {
        m->legna = legna_iniziale;
        return false;
    }
    a->rete_pesci = true;
    return true;
}

bool costruisci_cisterna(Magazzino *m, Attrezzi *a) {
    if (m == NULL || a == NULL || a->cisterna) return false;
    int legna_iniziale = m->legna;
    if (!modifica_quantita(&m->legna, 4, false)) return false;
    if (!modifica_quantita(&m->corda, 1, false)) {
        m->legna = legna_iniziale;
        return false;
    }
    a->cisterna = true;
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
    return o != NULL && imposta_flag(&o->olio_lampada, true);
}

bool aggiungi_lente_faro(Oggetti_Faro *o) {
    return o != NULL && imposta_flag(&o->lente_faro, true);
}

bool aggiungi_chiave_faro(Oggetti_Faro *o) {
    return o != NULL && imposta_flag(&o->chiave_faro, true);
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
