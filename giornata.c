#include "giornata.h"
#include "naufraghi.h"

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

/* TODO:
 * [ ] Aggiungere le azioni al menu dell’accampamento.
 * [ ] Implementare la raccolta seguendo la Tabella 1 del regolamento.
 * [ ] Implementare Riposa e i suoi effetti.
 * [ ] Collegare entrambe le azioni alla fase di Sera quando richiesto dalle regole.
*/

bool riposo(Partita *p) {
    if (p == NULL) return false;

    return gestisci_riposo_squadra(&p->squadra);
}

bool fase_sera(Partita *p) {
    if (p == NULL) return false;
    if (p->stato_partita != PARTITA_IN_CORSO) return false;

    if (p->squadra.numero_naufraghi == 0) { // verificare se la squadra è vuota
        p->stato_partita = PARTITA_PERSA;
        return true;
    }

    /*
     * gestire il consumo della squadra, passando magazzino, squadra e attrezzi alla funzione che hai già fatto
     * applicare gli effetti serali degli attrezzi
    */
    bool consumo_squadra = gestisci_consumo_squadra(&p->magazzino, &p->squadra, &p->attrezzi);

    if (consumo_squadra == false) return false;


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

static Naufrago *scelta_naufrago(Squadra *s) {
    /* TODO
     * [X] Definire cosa deve restituire scelta_naufrago(): il naufrago selezionato oppure un esito che segnali una scelta non valida.
     * [X] Usare lista_naufraghi_spedizione() per elencare i naufraghi idonei.
     * [X] Gestire lista vuota, input non valido e liberazione della lista temporanea.
     * [X] Aggiornare le dichiarazioni in giornata.h se serve passare alla funzione la partita o restituire il naufrago scelto.
    */

    Candidato *candidati = lista_naufraghi_spedizione(s);
    if (candidati == NULL) {
        printf("Non ci sono naufraghi disponibili\n");
        return NULL;
    }

    for (Candidato *c = candidati; c != NULL; c = c->next) {
        printf("ID %d (salute %d)\n",
            c->naufrago->identificativo,
            c->naufrago->salute);
    }

    // Utente seleziona ID naufrago per spedizione
    printf("Inserisci l'ID del naufrago");
    int id;
    Naufrago *scelto = NULL;

    if (scanf("%d", &id) == 1) {
        for (Candidato *c = candidati; c != NULL; c = c->next) {
            if (c->naufrago->identificativo == id) {
                scelto = c->naufrago;
                break;
            }
        }
    }

    if (scelto == NULL) {
        printf("Scelta non valida\n");
    }

    while (candidati != NULL) {
        Candidato *prossimo = candidati;
        free(candidati);
        candidati = prossimo;
    }

    return scelto;
}

bool gestisci_spedizione(Partita *p) {
    if (p == NULL) return NULL;

    printf("Selezionare il naufrago da spedire\n");
    Naufrago *scelto = scelta_naufrago(&p->squadra);
    if (scelto == NULL) return false;
    // TODO: Gestione movimento naufrago tramite wasd - LORENZO


    // TODO: Mandare utente sul posto - NICOLA

    return true;
}
