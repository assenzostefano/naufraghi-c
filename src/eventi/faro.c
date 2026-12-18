#include <stddef.h>
#include <stdio.h>

#include "../comune/dado.h"
#include "../comune/input.h"
#include "../risorse/risorse.h"
#include "faro.h"

/**
 * @file faro.c
 * @brief Gestione faro
*/

/**
 * @brief Genera i numeri mancanti della combinazione del faro.
 *
 * Per ogni elemento di @p p->numeri che vale @c 0, genera una cifra
 * da 1 a 9 e la salva nella posizione corrispondente. Gli elementi
 * già diversi da zero non vengono modificati.
 *
 * @param[in, out] p Partita in cui salvare la combinazione.
 * @retval true La combinazione è stata generata.
 * @retval false @p p è @c NULL.
 *
 * @pre @p p->numeri deve contenere almeno 4 elementi.
 *
 * @see missione_faro()
*/

static bool genera_combinazione_faro(Partita *p) {
    if (p == NULL) return false;
    for (int i = 0; i < 4; i++) {
        if (p->numeri[i] == 0) {
            p->numeri[i] = tiraDado(9);
        }
    }
    return true;
}

bool verifica_requisiti_faro(const Partita *p) {
    if (p == NULL) return false;
    if (p->oggetti_faro.olio_lampada == true && p->oggetti_faro.lente_faro == true && p->oggetti_faro.chiave_faro == true) {
        if (p->magazzino.legna >= 10) {
            return true;
        }
    }
    return false;
}

/**
 * @brief Confronta il tentativo con la combinazione segreta.
 *
 * Conta quante cifre sono corrette e nella posizione esatta e quante
 * sono corrette ma in una posizione diversa. Ogni cifra viene conteggiata
 * al massimo una volta, anche in presenza di duplicati.
 *
 * @param[in] segreto Combinazione corretta di 4 cifre.
 * @param[in] utente Combinazione inserita dal giocatore.
 * @param[out] posto_giusto Numero di cifre corrette nella posizione esatta.
 * @param[out] posto_sbagliato Numero di cifre corrette nella posizione errata.
 *
 * @pre @p segreto e @p utente devono puntare ciascuno ad almeno 4 interi.
 * @pre @p posto_giusto e @p posto_sbagliato devono essere puntatori validi.
 *
 * @see sequenza_indovinata()
*/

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

/**
 * @brief Acquisisce dal giocatore le quattro cifre del tentativo.
 *
 * Legge quattro interi, ciascuno compreso tra 1 e 9, e li salva
 * nell'array fornito. Se l'input termina durante la lettura, interrompe
 * l'acquisizione e restituisce @c false.
 *
 * @param[out] numeri_utente Array di almeno 4 interi in cui salvare
 *                           le cifre inserite.
 * @retval true Sono state acquisite tutte e quattro le cifre.
 * @retval false L'input è terminato prima del completamento.
 *
 * @pre @p numeri_utente deve puntare ad almeno 4 interi.
 *
 * @par Esempio
 * @code{.c}
 * int tentativo[4];
 *
 * if (output_numeri(tentativo)) {
 *     printf("Tentativo acquisito: %d %d %d %d\n",
 *            tentativo[0], tentativo[1],
 *            tentativo[2], tentativo[3]);
 * } else {
 *     printf("Inserimento interrotto\n");
 * }
 * @endcode
 *
 * @see missione_faro()
*/

static bool output_numeri(int numeri_utente[4]) {
    for (int i = 0; i < 4; i++) {
        int input;

        while (true) {
            printf("Inserisci la cifra %d di 4 (da 1 a 9): ", i + 1);

            input = leggi_intero();
            if (input == -1) {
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

/**
 * @brief Verifica se il tentativo corrisponde alla combinazione segreta.
 *
 * Confronta le quattro cifre del tentativo con la combinazione salvata
 * in @p p. Se sono tutte corrette e nella posizione esatta, imposta lo
 * stato della partita a @c PARTITA_VINTA.
 *
 * @param[in, out] p Partita contenente la combinazione segreta e il cui
 *                   stato viene aggiornato in caso di vittoria.
 * @param[in] numeri_utente Array di almeno 4 interi con il tentativo.
 * @retval true Il tentativo è corretto e la partita viene impostata come vinta.
 * @retval false Il tentativo non è corretto.
 *
 * @pre @p p deve essere valido e contenere una combinazione di 4 cifre.
 * @pre @p numeri_utente deve puntare ad almeno 4 interi.
 *
 * @par Esempio
 * @code{.c}
 * Partita partita = {0};
 * partita.numeri[0] = 1;
 * partita.numeri[1] = 2;
 * partita.numeri[2] = 3;
 * partita.numeri[3] = 4;
 *
 * int tentativo[4] = {1, 2, 3, 4};
 * if (sequenza_indovinata(&partita, tentativo)) {
 *     printf("Combinazione indovinata!\n");
 * }
 * @endcode
 *
 * @see controlla_tentativo(), missione_faro()
*/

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
        printf("Tentativo %d di 8.\n", p->tentativi + 1);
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