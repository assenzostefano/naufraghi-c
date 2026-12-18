/**
 * @file giornata.c
 * @brief Gestione giornata
*/

#include "giornata.h"
#include "../eventi/faro.h"
#include "../comune/dado.h"
#include "../comune/input.h"
#include "../mappa/controllo_spedizione.h"
#include "../naufraghi/naufraghi.h"
#include "../risorse/risorse.h"

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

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
            // Tornare all'accampamento non completa un'azione e non consuma il giorno.
            return false;

        default:
            printf("Scelta non valida.\n");
            return false;
    }
}

bool gestisci_raccolta(Partita *p) {
    if (p == NULL) return false;
    if (p->squadra.testa == NULL) {
        printf("La squadra è vuota: non ci sono naufraghi che possano raccogliere.\n");
        return false;
    }

    int idonei = 0;
    for (Naufrago *n = p->squadra.testa; n != NULL; n = n->next)
        if (n->salute >= 3) idonei++;
    if (idonei == 0) {
        printf("Nessun naufrago ha almeno 3 punti salute: oggi non è possibile raccogliere.\n");
        return false;
    }
    /* Preflight del massimo possibile: gli esiti casuali non possono lasciare
       la raccolta applicata solo in parte per esaurimento di un contatore. */
    long long massimo = (long long)idonei * 2;
    long long bonus_sorgente = p->sorgente_scoperta ? 2 : 0;
    if (p->magazzino.legna < 0 || p->magazzino.cibo < 0 || p->magazzino.acqua < 0
        || p->magazzino.legna > INT_MAX - massimo
        || p->magazzino.cibo > INT_MAX - massimo
        || p->magazzino.acqua > INT_MAX - massimo - bonus_sorgente) {
        printf("Capacità delle risorse esaurita: raccolta annullata.\n");
        return false;
    }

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

bool scopri_sorgente(Partita *p) {
    if (p == NULL) return false;
    if (p->sorgente_scoperta) return true;
    if (!aggiungi_acqua(&p->magazzino, 4)) return false;
    p->sorgente_scoperta = true;
    return true;
}

bool riposo(Partita *p) {
    if (p == NULL) return false;

    return gestisci_riposo_squadra(&p->squadra);
}

bool fase_sera(Partita *p) {
    if (p == NULL) return false;
    if (p->stato_partita != PARTITA_IN_CORSO) return false;

    if (p->squadra.numero_naufraghi == 0) {
        p->stato_partita = PARTITA_PERSA;
        return true;
    }

    /* Il regolamento applica produzione degli attrezzi dopo i consumi individuali. */
    bool consumo_squadra = gestisci_consumo_squadra(&p->magazzino, &p->squadra, &p->attrezzi);

    if (consumo_squadra == false) return false;


    if (p->squadra.numero_naufraghi == 0) {
        p->stato_partita = PARTITA_PERSA;
        return true;
    }

    if (p->giorno >= 30) { // La sconfitta scatta dopo aver giocato la giornata 30.
        p->stato_partita = PARTITA_PERSA;
        return true;
    }

    p->giorno++; // se la partita continua, avanzare il giorno

    return true;
}

/**
 * @brief Mostra e acquisisce la scelta di un naufrago idoneo alla spedizione.
 *
 * Elenca gli ID e la salute dei naufraghi candidati, poi chiede al giocatore
 * di selezionarne uno tramite ID. Libera la lista temporanea dei candidati
 * prima di restituire il risultato.
 *
 * @param[in] s Squadra da cui selezionare un naufrago.
 * @return Puntatore al naufrago selezionato, oppure @c NULL se non ci sono
 *         candidati, la scelta non è valida o non è possibile preparare la
 *         lista dei candidati.
*/
static Naufrago *scelta_naufrago(Squadra *s) {
    Candidato *candidati = NULL;
    if (!lista_naufraghi_spedizione_esito(s, &candidati)) {
        printf("Memoria insufficiente per preparare la spedizione.\n");
        return NULL;
    }
    if (candidati == NULL) {
        printf("Non ci sono naufraghi idonei alla spedizione.\n");
        return NULL;
    }

    for (Candidato *c = candidati; c != NULL; c = c->next) {
        printf("ID %d (salute %d)\n",
            c->naufrago->identificativo,
            c->naufrago->salute);
    }

    printf("Inserisci l'ID del naufrago: ");
    int id = leggi_intero();
    Naufrago *scelto = NULL;

    for (Candidato *c = candidati; c != NULL; c = c->next) {
        if (c->naufrago->identificativo == id) {
            scelto = c->naufrago;
            break;
        }
    }

    if (scelto == NULL) {
        printf("Scelta non valida\n");
    }

    while (candidati != NULL) {
        Candidato *prossimo = candidati->next;
        free(candidati);
        candidati = prossimo;
    }

    return scelto;
}

bool gestisci_spedizione(Partita *p) {
    if (p == NULL) return false;

    printf("Selezionare il naufrago da spedire:\n");
    Naufrago *scelto = scelta_naufrago(&p->squadra);
    if (scelto == NULL) return false;

    return esegui_spedizione_partita(p, scelto);
}