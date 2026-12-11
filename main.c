#include <stdio.h>

#include "giornata.h"
#include "naufraghi.h"
#include "partita.h"
#include "risorse.h"
#include "tipi.h"

typedef enum Scelta_Menu {
    SPEDIZIONE = 1,
    RACCOLTA,
    RIPOSO,
    MAGAZZINO,
    LABORATORIO,
    USCITA
} Scelta_Menu;

// TODO: Forse si potrebbe creare una sorta di libreria per cose di sistema per gestire meglio gli errori da parte nostra o utente, già li uso su FARO
static int input_utente(void) {
    int input;
    int risultato = scanf("%d", &input);

    if (risultato == 1) {
        return input;
    }

    if (risultato == EOF) {
        return -1;
    }

    int carattere;
    while ((carattere = getchar()) != '\n' && carattere != EOF) {
    }

    return 0;
}

static Scelta_Menu menu_accampamento(const Partita *p) {
    /*
     * ESEMPIO del Menu dell’Accampamento (PDF)
     * Giorno 7 su 30 | Naufraghi vivi : 4 | Cibo 6 | Acqua 3 | Legna 5 | Corda 1
     * Oggetti chiave trovati: Lente del faro, Chiave del faro
     * Menu dell’Accampamento:
     *      1. Intraprendi una spedizione
     *      2. Raccogli risorse nelle vicinanze
     *      3. Riposa
     *      4. Magazzino e Squadra
     *      5. Laboratorio
     *      6. Esci
     *      Seleziona una delle opzioni del menu [1 -6]:
    */
    if (p == NULL) return false;

    printf("Giorno %d su %d | Naufraghi vivi: %d | Cibo %d | Acqua %d | Legna %d | Corda %d\n",
        p->giorno, 30, p->squadra.numero_naufraghi, p->magazzino.cibo, p->magazzino.acqua, p->magazzino.legna, p->magazzino.corda);
    printf("Oggetti chiave trovati: %s %s %s\n",
        ((p->oggetti_faro.olio_lampada == true) ? "SI" : "NO"), ((p->oggetti_faro.lente_faro == true) ? "SI" : "NO"), ((p->oggetti_faro.chiave_faro == true) ? "SI" : "NO"));
    printf("Menu dell'Accampamento: \n");
    printf("1. Intraprendi una spedizione\n");
    printf("2. Raccogli risorse nelle vicinanze\n");
    printf("3. Riposa\n");
    printf("4. Magazzino e Squadra\n");
    printf("5. Laboratorio\n");
    printf("6. Esci\n");

    printf("Seleziona un'opzione [1-6]: ");

    int input = input_utente();

    if (input == -1) {
        return USCITA;
    }

    if (input < SPEDIZIONE || input > USCITA) {
        return 0;
    }

    return (Scelta_Menu)input;
}

int main(void) {
    // TODO: In realtà dovrei prima mettere il menù di NICCOLO e poi far partire il menù accampamento
    /* TODO:
     * [X] Creare il menu dell’accampamento.
     * [ ] Collegare le opzioni del menu alle funzioni implementate.
     * [X] Ripetere il ciclo finché la partita resta in corso.
     * [X] Terminare il gioco quando lo stato diventa vinto o perso.
     * [ ] Mostrare un riepilogo finale coerente con l’esito.
    */
    Partita p;
    if (!inizializza_partita(&p)) return 1;

    bool uscita_richiesta = false;

    while (p.stato_partita == PARTITA_IN_CORSO && !uscita_richiesta) {
        // TODO: Da finire
        Scelta_Menu menu = menu_accampamento(&p);
        bool spedizione_completata = false;

        switch (menu) {
            case SPEDIZIONE:
                spedizione_completata = gestisci_spedizione(&p);
                break;

            case RACCOLTA:
                // TODO: ANCORA DA FARE MEA CULPA
                break;

            case RIPOSO:
                spedizione_completata = riposo(&p);
                break;

            case MAGAZZINO:
                mostraMagazzino(&p.magazzino);
                mostraNaufraghi_user(&p.squadra);
                break;

            case LABORATORIO:
                // TODO: ANCORA DA FARE MEA CULPA
                break;

            case USCITA:
                char conferma;
                printf("Stai lasciando l’isola: perderai i tuoi progressi. Sei sicuro di voler procedere? [Si/No]\n");
                // TODO: Da rivedere
                if (scanf(" %c", &conferma) != 1) {
                    uscita_richiesta = true;
                } else if (conferma == 'S' || conferma == 's') {
                    uscita_richiesta = true;
                } else if (conferma == 'N' || conferma == 'n') {
                    uscita_richiesta = false;
                } else {
                    printf("Risposta non valida! Riprovare\n");
                }

                break;
        }

        if (spedizione_completata && p.stato_partita == PARTITA_IN_CORSO) {
            fase_sera(&p);
        }

        if (p.stato_partita == PARTITA_VINTA) {
            printf("Siete stati salvati! Congratulazioni, hai vinto!\n");
            printf("Giorno %d | Naufraghi sopravvissuti %d\n", p.giorno, p.squadra.numero_naufraghi);
        } else if (p.stato_partita == PARTITA_PERSA) {
            printf("GAME OVER!\n"); // TODO: Da rivedere a causa game_over su partita.c
        }
    }

    return 0;
}
