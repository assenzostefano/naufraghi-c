#include "giornata.h"
#include "naufraghi.h"

#include <stddef.h>
#include <stdlib.h>

/* TODO:
 * [ ] Aggiungere le azioni al menu dell’accampamento.
 * [ ] Implementare la raccolta seguendo la Tabella 1 del regolamento.
 * [ ] Implementare Riposa e i suoi effetti.
 * [ ] Collegare entrambe le azioni alla fase di Sera quando richiesto dalle regole.
*/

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

bool scelta_naufrago(Squadra *s) {

    /* TODO
     * [ ] Definire cosa deve restituire scelta_naufrago(): il naufrago selezionato oppure un esito che segnali una scelta non valida.
     * [ ] Usare lista_naufraghi_spedizione() per elencare i naufraghi idonei.
     * [ ] Gestire lista vuota, input non valido e liberazione della lista temporanea.
     * [ ] Aggiornare le dichiarazioni in giornata.h se serve passare alla funzione la partita o restituire il naufrago scelto.
    */

    return true;
}

bool gestisci_spedizione(Squadra *s) {
    if (s == NULL) return NULL;

    /* TODO:
     * [ ] Completare gestisci_spedizione() e darle accesso a Partita.
     * [ ] Chiedere al giocatore quale naufrago mandare.
     * [ ] Collegare le possibili destinazioni e i relativi esiti previsti dal regolamento.
     * [ ] Per la destinazione faro, chiamare prima verifica_requisiti_faro().
     * [ ] Se i requisiti mancano, comunicarlo e lasciare proseguire la spedizione secondo le regole.
     * [ ] Definire chiaramente cosa indica il valore restituito da gestisci_spedizione().
    */
}