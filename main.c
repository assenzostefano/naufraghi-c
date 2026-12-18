/**
 * @file controllo_spedizione.c
 * @brief Gestione controllo spedizioni
*/

#include <stdio.h>

#include "src/partita/giornata.h"
#include "src/eventi/faro.h"
#include "src/comune/dado.h"
#include "src/comune/input.h"
#include "src/naufraghi/naufraghi.h"
#include "src/partita/partita.h"
#include "src/risorse/risorse.h"
#include "src/comune/tipi.h"

typedef enum Scelta_Menu {
    SPEDIZIONE = 1,
    RACCOLTA,
    RIPOSO,
    MAGAZZINO,
    LABORATORIO,
    USCITA
} Scelta_Menu;

static Scelta_Menu menu_accampamento(const Partita *p) {
    if (p == NULL) return false;

    printf("Giorno %d su %d | Naufraghi vivi: %d | Cibo %d | Acqua %d | Legna %d | Corda %d\n",
        p->giorno, 30, p->squadra.numero_naufraghi, p->magazzino.cibo, p->magazzino.acqua, p->magazzino.legna, p->magazzino.corda);
    mostraAttrezzi_user(&p->attrezzi);
    mostraOggettiFaro_user(&p->oggetti_faro);
    printf("Menu dell'Accampamento: \n");
    printf("1. Intraprendi una spedizione\n");
    printf("2. Raccogli risorse nelle vicinanze\n");
    printf("3. Riposa\n");
    printf("4. Magazzino e Squadra\n");
    printf("5. Laboratorio\n");
    printf("6. Esci\n");

    printf("Seleziona un'opzione [1-6]: ");

    int input = leggi_intero();

    if (input == -1) {
        return USCITA;
    }

    if (input < SPEDIZIONE || input > USCITA) {
        return 0;
    }

    return (Scelta_Menu)input;
}

int main(void) {
    inizializzaDado();
    Partita p;
    if (!inizializza_partita(&p)) {
        libera_squadra(&p.squadra);
        return 1;
    }

    while (p.stato_partita == PARTITA_IN_CORSO) {
        if (game_over(&p)) {
            printf("GAME OVER!\n");
            break;
        }
        Scelta_Menu menu = menu_accampamento(&p);
        bool azione_completata = false;

        switch (menu) {
            case SPEDIZIONE:
                azione_completata = gestisci_spedizione(&p);
                break;

            case RACCOLTA:
                azione_completata = gestisci_raccolta(&p);
                break;

            case RIPOSO:
                azione_completata = riposo(&p);
                break;

            case MAGAZZINO:
                mostraMagazzino(&p.magazzino);
                mostraNaufraghi_user(&p.squadra);
                break;

            case LABORATORIO:
                gestisci_laboratorio(&p);
                break;

            case USCITA: {
                printf("Stai lasciando l’isola: perderai i tuoi progressi. Sei sicuro di voler procedere? [1 = Si, 2 = No]: ");
                int conferma = leggi_intero();
                if (conferma == -1 || conferma == 1) {
                    p.stato_partita = PARTITA_ABBANDONATA;
                } else if (conferma == 2) {
                    // Resta nella partita e torna al menu.
                } else {
                    printf("Risposta non valida! Riprovare\n");
                }

                break;
            }

            default:
                printf("Opzione non valida. Scegli un numero da 1 a 6.\n");
                break;
        }

        if (azione_completata && p.stato_partita == PARTITA_IN_CORSO) {
            fase_sera(&p);
        }

        // Controlla la sconfitta dopo le azioni e gli eventuali effetti serali.
        game_over(&p);

        if (p.stato_partita == PARTITA_VINTA) {
            printf("Siete stati salvati! Congratulazioni, hai vinto!\n");
            printf("Giorno %d | Naufraghi sopravvissuti %d\n", p.giorno, p.squadra.numero_naufraghi);
        } else if (p.stato_partita == PARTITA_PERSA) {
            printf("GAME OVER!\n");
        } else if (p.stato_partita == PARTITA_ABBANDONATA) {
            printf("Partita abbandonata. I progressi non sono stati salvati.\n");
        }
    }

    libera_squadra(&p.squadra);
    return 0;
}
