#include "faro.h"

#include <stddef.h>
#include <stdlib.h>
#include <time.h>
#include <stdio.h>

#include "magazzino.h"
#include "tipi.h"

/* TODO:
 * [X] verificare che il naufrago possieda Olio, Lente e Chiave e che il magazzino abbia almeno 10 Legna;
 * [X] se manca un requisito, segnalare che la missione non può iniziare e lasciare proseguire la spedizione;
 * [X] generare la combinazione di quattro cifre da 1 a 9 solo al primo tentativo;
 * [] gestire fino a otto tentativi e, per ciascuno, contare le cifre giuste al posto giusto e quelle giuste al posto sbagliato, tenendo conto delle cifre ripetute;
 * [] se i tentativi finiscono, consumare 10 Legna e conservare la combinazione per un tentativo futuro;
 * [] se la combinazione viene indovinata, impostare la partita come vinta e mostrare giorno e naufraghi sopravvissuti.
*/

static bool genera_combinazione_faro(Partita *p) {
    if (p == NULL) return false;
    for (int i = 0; i < 4; i++) {
        if (p->numeri[i] == 0) {
            p->numeri[i] = 1 + rand() % (9 - 1 + 1);
        }
    }
    return true;
}

void segreto_faro() { // !!!! DA AVVIARE A INIZIO PARTITA, SOLO UNA VOLTA !!!!
    srand(time(NULL));
}

bool verifica_requisiti_faro(Partita *p) {
    if (p == NULL) return false; // TODO: Scrivere così anche nel resto dei casi (forse)
    if (p->oggetti_faro.olio_lampada == true && p->oggetti_faro.lente_faro == true && p->oggetti_faro.chiave_faro == true) {
        if (p->magazzino.legna >= 10) {
            return true;
        }
    }
    return false;
}

// TODO: Da rivedere
static void controlla_tentativo(const int segreto[], const int utente[], int *posto_giusto, int *posto_sbagliato) {
    *posto_giusto = 0;
    *posto_sbagliato = 0;

    // Tengono traccia degli elementi già abbinati per gestire i duplicati
    bool usato_segreto[4] = {false};
    bool usato_utente[4] = {false};

    // 1° PASSAGGIO: Trova numeri giusti al posto giusto
    for (int i = 0; i < 4; i++) {
        if (utente[i] == segreto[i]) {
            (*posto_giusto)++;
            usato_segreto[i] = true;
            usato_utente[i] = true;
        }
    }

    // 2° PASSAGGIO: Trova numeri giusti al posto sbagliato
    for (int i = 0; i < 4; i++) {
        if (usato_utente[i]) continue; // Già contato al posto giusto

        for (int j = 0; j < 4; j++) {
            if (!usato_segreto[j] && utente[i] == segreto[j]) {
                (*posto_sbagliato)++;
                usato_segreto[j] = true; // Marca come usato per non ricontarlo
                break;
            }
        }
    }
}

bool missione_faro(Partita *p) {
    if (genera_combinazione_faro(p) == false) return false;

    if (p->tentativi >= 8) {
        consuma_legna(&p->magazzino, 10);
        p->tentativi = 0;
        // TODO: Aggiungere GAMEOVER in caso manca la legna
        return false;
    }

    int numeri_utente[4];
    for (int i = 0; i < 3; i++) {
        printf("Inserire numero: \n");
        scanf("%d", &numeri_utente[i]);
    }

    // TODO: Da rivedere
    int giusti_posto_giusto = 0;
    int giusti_posto_sbagliato = 0;
    controlla_tentativo(p->numeri, numeri_utente, &giusti_posto_giusto, &giusti_posto_sbagliato);

    if (giusti_posto_giusto == 4) {
        printf("Hai indovinato tutti i numeri nell'ordine esatto!\n");
    } else {
        printf("Numeri giusti al posto giusto: %d\n", giusti_posto_giusto);
        printf("Numeri giusti al posto sbagliato: %d\n", giusti_posto_sbagliato);
    }
    p->tentativi++; // Nuovo tentativo

    return true;
}
