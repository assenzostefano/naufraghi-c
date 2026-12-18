/**
 * @file naufraghi.c
 * @brief Gestione naufraghi
*/

#include "naufraghi.h"
#include "../risorse/risorse.h"

#include <limits.h> // TODO: Da rivedere
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

void inizializza_squadra(Squadra *s) {
    if (s != NULL) {
        s->testa = NULL;
        s->coda = NULL;
        s->numero_naufraghi = 0;
        s->prossimo_naufrago = 1;
    }
}

void libera_squadra(Squadra *s) {
    if (s == NULL) return;

    Naufrago *corrente = s->testa;
    while (corrente != NULL) {
        Naufrago *successivo = corrente->next;
        free(corrente);
        corrente = successivo;
    }

    s->testa = NULL;
    s->coda = NULL;
    s->numero_naufraghi = 0;
}

bool aggiungi_naufrago(Squadra *s, const int salute) {
    if (s == NULL) return false;

    if (salute > 10 || salute < 0) return false;
    /* INT_MAX è riservato come valore di esaurimento per evitare overflow
     * quando si aggiorna il prossimo identificativo. */
    if (s->prossimo_naufrago <= 0 || s->prossimo_naufrago == INT_MAX
        || s->numero_naufraghi < 0 || s->numero_naufraghi == INT_MAX) return false;

    Naufrago *n = malloc(sizeof(Naufrago));
    if (n == NULL) return false;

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

bool rimuovi_naufrago(Squadra *s, const int identificativo) {
    // s == NULL (Non abbiamo una squadra valida), s->testa == NULL (La squadra esiste ma non ci sono naufraghi)
    if (s == NULL || s->testa == NULL) return false;

    Naufrago *corrente = s->testa; // Naufrago che stiamo controllando
    Naufrago *precedente = NULL; // Naufrago precedente a quello corrente

    while (corrente != NULL && corrente->identificativo != identificativo) {
        precedente = corrente; // Salva posizione attuale come precedente
        corrente = corrente->next; // Sposta corrente al prossimo naufrago
    }

    if (corrente == NULL) return false; // Controlla se siamo a fine lista, quindi non è stato trovato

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

Naufrago *trova_naufrago(Squadra *s, const int identificativo) {
    if (s == NULL) return NULL;

    for (Naufrago *corrente = s->testa;
         corrente != NULL;
         corrente = corrente->next) {
        if (corrente->identificativo == identificativo) return corrente;
    }

    return NULL;
}

/**
 * @brief Consuma cibo e acqua per un naufrago e aggiorna la sua salute.
 *
 * Tenta di consumare una unità di cibo e una di acqua del magazzino.
 * Per ogni risorsa che non può essere consumata, riduce la salute del
 * naufrago di 2 punti. La salute non può scendere sotto zero.
 *
 * @param[in, out] p Magazzino da cui consumare cibo e acqua.
 * @param[in, out] n Naufrago la cui salute viene aggiornata.
 *
 * @retval true Il naufrago ha ancora salute maggiore di zero.
 * @retval false Il naufrago ha raggiunto salute zero.
 *
 * @pre @p p e @p n devono essere puntatori validi.
 * @pre La salute di @p n deve essere non negativa.
 *
 * @note Se @p p è @c NULL, il consumo di entrambe le risorse fallisce
 *       e la salute di @p n viene ridotta di 4 punti.
 *
 * @warning Se @p n è @c NULL, la funzione non è sicura: deferenzia
 *          il puntatore. Il chiamante deve passare un naufrago valido.
 *
 * @see gestisci_consumo_squadra()
*/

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
    if (n->salute == 0) return false; // DEAD

    return true; // VIVO
}

/**
 * @brief Recupera la salute di un naufrago.
 *
 * Aumenta di 3 punti la salute del naufrago,
 * massimo di 10.
 *
 * @param[in, out] n Naufrago a cui ripristinare la salute.
 * @retval true La salute è stata aggiornata.
 * @retval false @p n è @c NULL; in questo caso la salute non viene modificata.
 *
 * @see gestisci_riposo_squadra()
*/

static bool recupera_salute_naufrago(Naufrago *n) { // PRIVATE
    if (n == NULL) return false;

    n->salute += 3;
    if (n->salute > 10) {
        n->salute = 10;
    }

    return true;
}

bool gestisci_consumo_squadra(Magazzino *p, Squadra *s, Attrezzi *a) {
    if (p == NULL) return false;
    if (s == NULL) return false;
    if (a == NULL) return false;

    /* Evita di consumare risorse e salute se la produzione serale non può
       essere registrata nei contatori. */
    if ((a->rete_pesci && (p->cibo < 0 || p->cibo == INT_MAX))
        || (a->cisterna && (p->acqua < 0 || p->acqua == INT_MAX))) return false;

    Naufrago *corrente = s->testa;

    while (corrente != NULL) {
        Naufrago *successivo = corrente->next;
        bool consumo = consuma_risorse_naufrago(p, corrente);

        if (!consumo) {
            bool rimozione = rimuovi_naufrago(s, corrente->identificativo);
            if (!rimozione) return false;
        }
        corrente = successivo;
    }

    if (a->rete_pesci == 1) {
        if (!aggiungi_cibo(p, 1)) return false;
    }

    if (a->cisterna == 1) {
        if (!aggiungi_acqua(p, 1)) return false;
    }

    return true;
}

bool gestisci_riposo_squadra(Squadra *s) {
    if (s == NULL) return false;

    for (Naufrago *corrente = s->testa;
         corrente != NULL;
         corrente = corrente->next) {
        if (!recupera_salute_naufrago(corrente)) {
            return false;
        }
    }

    return true;
}

bool lista_naufraghi_spedizione_esito(Squadra *s, Candidato **lista) {
    if (s == NULL || lista == NULL) return false;
    *lista = NULL;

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
                return false;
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

    *lista = testa;
    return true;
}

Candidato * lista_naufraghi_spedizione(Squadra *s) {
    Candidato *lista = NULL;
    if (!lista_naufraghi_spedizione_esito(s, &lista)) return NULL;
    return lista;
}

bool mostraNaufraghi_user(const Squadra *s) { // thanks Nicola
    if (s == NULL) return false;

    printf("=== SQUADRA ===\n");

    if (s->testa == NULL) {
        printf("Nessun naufrago nella squadra.\n");
    } else {
        for (const Naufrago *corrente = s->testa;
             corrente != NULL;
             corrente = corrente->next) {
            printf("Naufrago %d | Salute: %d/10\n",
                corrente->identificativo,
                corrente->salute);
        }
    }

    printf("==============\n");
    return true;
}