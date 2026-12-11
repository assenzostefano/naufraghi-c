#include "giornata.h"
#include "input.h"
#include "naufraghi.h"
#include "risorse.h"

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

/* TODO:
 * [ ] Aggiungere le azioni al menu dell’accampamento.
 * [ ] Implementare la raccolta seguendo la Tabella 1 del regolamento.
 * [ ] Implementare Riposa e i suoi effetti.
 * [ ] Collegare entrambe le azioni alla fase di Sera quando richiesto dalle regole.
*/

// TODO: Funzione di Nicola da spostare dopo
static int tiraDado(int max) { // da zero a max
    int res = rand() % max;
    return res + 1;
}

bool gestisci_laboratorio(Partita *p) {
    if (p == NULL) return false;

    printf("=== LABORATORIO ===\n");
    printf("1. Costruisci corda (2 legna)\n");
    printf("2. Prepara infuso di erbe (2 cibo)\n");
    printf("3. Costruisci rete per pesci (2 legna, 2 corda)\n");
    printf("4. Costruisci cisterna (4 legna, 1 corda)\n");
    printf("5. Usa un infuso di erbe\n");
    printf("6. Torna all'accampamento\n");
    printf("Scegli: ");

    int scelta = leggi_intero();
    if (scelta == -1 || scelta == 0) {
        printf("Scelta non valida.\n");
        return false;
    }

    switch (scelta) {
        case 1:
            if (!costruisci_corda(&p->magazzino)) {
                printf("Servono 2 legna per costruire una corda.\n");
                return false;
            }
            printf("Hai costruito 1 corda.\n");
            return true;

        case 2:
            if (p->magazzino.cibo < 2) {
                printf("Servono 2 cibo per preparare un infuso.\n");
                return false;
            }
            if (!prepara_infuso(&p->magazzino)) return false;
            printf("Infuso preparato. In magazzino: %d.\n", p->magazzino.infusi_erbe);
            return true;

        case 3:
            if (p->attrezzi.rete_pesci) {
                printf("La rete per pesci è già stata costruita.\n");
                return false;
            }
            if (!costruisci_rete_pesci(&p->magazzino, &p->attrezzi)) {
                printf("Servono 2 legna e 2 corde per costruire la rete.\n");
                return false;
            }
            printf("Hai costruito la rete per pesci. Da sera produrrà 1 cibo.\n");
            return true;

        case 4:
            if (p->attrezzi.cisterna) {
                printf("La cisterna è già stata costruita.\n");
                return false;
            }
            if (!costruisci_cisterna(&p->magazzino, &p->attrezzi)) {
                printf("Servono 4 legna e 1 corda per costruire la cisterna.\n");
                return false;
            }
            printf("Hai costruito la cisterna. Da sera produrrà 1 acqua.\n");
            return true;

        case 5: {
            if (p->magazzino.infusi_erbe < 1) {
                printf("Non hai infusi di erbe.\n");
                return false;
            }
            if (p->squadra.testa == NULL) {
                printf("Non ci sono naufraghi da curare.\n");
                return false;
            }
            for (Naufrago *n = p->squadra.testa; n != NULL; n = n->next)
                printf("ID %d (salute %d/10)\n", n->identificativo, n->salute);
            printf("ID da curare: ");
            int id = leggi_intero();
            Naufrago *bersaglio = trova_naufrago(&p->squadra, id);
            if (id <= 0 || bersaglio == NULL) {
                printf("ID non valido.\n");
                return false;
            }
            if (!consuma_infuso_erbe(&p->magazzino, 1)) return false;
            int cura = tiraDado(6), prima = bersaglio->salute;
            bersaglio->salute += cura;
            if (bersaglio->salute > 10) bersaglio->salute = 10;
            printf("Cura %d: salute %d -> %d/10.\n", cura, prima, bersaglio->salute);
            return true;
        }
        case 6:
            return true;

        default:
            printf("Scelta non valida.\n");
            return false;
    }
}

bool gestisci_raccolta(Partita *p) {
    /* TODO:
     * [ ] Il naufrago deve avere almeno 3 di salute
     * [ ] 1 - Il naufrago si ferisce: −2 salute
     * [ ] 2 - +2 Legna (Magazzino)
     * [ ] 3 - +2 Cibo
     * [ ] 4 - +2 Acqua
     * [ ] 5 - +1 Cibo, +1 Acqua
     * [ ] 6 - +2 Cibo, +2 Acqua
    */

    if (p == NULL) return false;

    for (Naufrago *corrente = p->squadra.testa;
         corrente != NULL;
         corrente = corrente->next) {
        if (corrente->salute < 3) continue;

        int risultato = tiraDado(6);
        printf("Naufrago %d tira %d. ", corrente->identificativo, risultato);

        switch (risultato) {
            case 1:
                corrente->salute -= 2;
                printf("Si ferisce e perde 2 salute (ora %d).\n", corrente->salute);
                break;

            case 2:
                if (!aggiungi_legna(&p->magazzino, 2)) return false;
                printf("Raccoglie 2 legna.\n");
                break;

            case 3:
                if (!aggiungi_cibo(&p->magazzino, 2)) return false;
                printf("Raccoglie 2 cibo.\n");
                break;

            case 4:
                if (!aggiungi_acqua(&p->magazzino, 2)) return false;
                printf("Raccoglie 2 acqua.\n");
                break;

            case 5:
                if (!aggiungi_cibo(&p->magazzino, 1)
                    || !aggiungi_acqua(&p->magazzino, 1)) return false;
                printf("Raccoglie 1 cibo e 1 acqua.\n");
                break;

            case 6:
                if (!aggiungi_cibo(&p->magazzino, 2)
                    || !aggiungi_acqua(&p->magazzino, 2)) return false;
                printf("Raccoglie 2 cibo e 2 acqua.\n");
                break;

            default:
                return false;
        }
    }

    if (p->sorgente_scoperta && !aggiungi_acqua(&p->magazzino, 2)) return false;

    return true;
}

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
