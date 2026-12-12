#include <stddef.h>
#include <stdlib.h>
#include <time.h>
#include <stdio.h>

#include "risorse.h"
#include "tipi.h"
#include "faro.h"

static bool genera_combinazione_faro(Partita *p) {
    if (p == NULL) return false;
    for (int i = 0; i < 4; i++) {
        if (p->numeri[i] == 0) {
            p->numeri[i] = 1 + rand() % (9 - 1 + 1);
        }
    }
    return true;
}

// USARE QUELLO DI NICOLA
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

static bool input_utente(int *input) {
    int risultato = scanf("%d", input);

    if (risultato == 1) {
        return true;
    }

    if (risultato == EOF) {
        return false;
    }

    int carattere;
    while ((carattere = getchar()) != '\n' && carattere != EOF) {
    }

    *input = 0;
    return true;
}

static bool output_numeri(int numeri_utente[4]) {
    for (int i = 0; i < 4; i++) {
        int input;

        while (true) {
            printf("Inserire numero:\n");

            if (!input_utente(&input)) {
                printf("Input terminato. Missione interrotta.\n");
                return false;
            }

            if (input >= 1 && input <= 9) {
                break;
            }

            printf("Inserisci un numero da 1 a 9.\n");
        }
        numeri_utente[i] = input;
    }

    return true;
}

static bool sequenza_indovinata(Partita *p, int numeri_utente[4]) {
    // TODO: Da rivedere
    int giusti_posto_giusto = 0;
    int giusti_posto_sbagliato = 0;
    controlla_tentativo(p->numeri, numeri_utente, &giusti_posto_giusto, &giusti_posto_sbagliato);

    if (giusti_posto_giusto == 4) {
        printf("Hai indovinato tutti i numeri nell'ordine esatto!\n");
        p->stato_partita = PARTITA_VINTA;
        return true;
    } else {
        printf("Numeri giusti al posto giusto: %d\n", giusti_posto_giusto);
        printf("Numeri giusti al posto sbagliato: %d\n", giusti_posto_sbagliato);
        printf("La ruggine resiste ancora.\n");
    }

    return false;
}

bool missione_faro(Partita *p) {
    if (p == NULL) return false;
    if (!verifica_requisiti_faro(p)) {
        printf("Per tentare la missione servono i tre oggetti del faro e almeno 10 legna.\n");
        return false;
    }
    if (genera_combinazione_faro(p) == false) return false;

    int numeri_utente[4];
    p->tentativi = 0;
    for (int i = 0; i < 8; i++) {
        printf("Tentativo %d di 8.\n", i + 1);
        if (!output_numeri(numeri_utente)) {
            printf("Input terminato. Missione interrotta.\n");
            return false;
        }
        p->tentativi++;

        if (sequenza_indovinata(p, numeri_utente)) {
            p->tentativi = 0;
            return true;
        }
    }

    if (!consuma_legna(&p->magazzino, 10)) return false;
    printf("Tentativi esauriti: hai perso 10 legna.\n");
    p->tentativi = 0;
    return true;
}
