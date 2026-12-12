#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#include "mappa.h"



static void ottieni_casella_bordo(int *r, int *c) {
    int lato = rand() % 4;

    switch (lato) {
        case 0: *r = 0; *c = rand() % DIM_MAPPA; break;             // Bordo superiore (riga 0)
        case 1: *r = DIM_MAPPA - 1; *c = rand() % DIM_MAPPA; break; // Bordo inferiore (riga 8)
        case 2: *r = rand() % DIM_MAPPA; *c = 0; break;             // Bordo sinistro (colonna 0)
        case 3: *r = rand() % DIM_MAPPA; *c = DIM_MAPPA - 1; break; // Bordo destro (colonna 8)
    }
}




void genera_mappa(Casella mappa[DIM_MAPPA][DIM_MAPPA]){

    for(int i=0; i < DIM_MAPPA; i++){
        for(int j=0; j<DIM_MAPPA; j++){

            mappa[i][j].stato = CASELLA_NASCOSTA;
        }
    }


    // Definizione dell'Accampamento
    mappa[RIGA_ACCAMPAMENTO][COL_ACCAMPAMENTO].tipo = ACCAMPAMENTO;
    mappa[RIGA_ACCAMPAMENTO][COL_ACCAMPAMENTO].stato = CASELLA_VISITATA;

    
    for(int i=0; i< DIM_MAPPA; i++){
        for(int j=0; j<DIM_MAPPA; j++){

            if(i == RIGA_ACCAMPAMENTO && j == COL_ACCAMPAMENTO) continue;  // Quando arrivo all'accampamento lo salto per evitare sovrascrizioni 

            if( i== 0 || i== DIM_MAPPA - 1 || j == 0 || j == DIM_MAPPA -1){   // Se sono nelle prime o ultime righe/colonne, le imposto come Spiaggia
                mappa[i][j].tipo = SPIAGGIA;
            } else{ // Se sono nei terreni all'interno, estraiamo randomicamente

                    //--- POSIZIONAMENTO FORESTA/PALUDE/COLLINA/SORGENTE/SENTIERO ---

                int dado = (rand() % 6) + 1;

                switch(dado){

                    case 1:
                    case 2:
                        mappa[i][j].tipo = FORESTA;  // In questo modo la foresta ha il doppio della probabilità ( come richiesto dalla tabella)
                        break;
                    case 3:
                        mappa[i][j].tipo = PALUDE;
                        break;
                    case 4: 
                        mappa[i][j].tipo = COLLINA;
                        break;
                    case 5:
                        mappa[i][j].tipo = SORGENTE;
                        break;
                    case 6:
                        mappa[i][j].tipo = SENTIERO;
                        break;
                }

            }

        }
    }



    // --- POSIZIONAMENTO RELITTO SUL BORDO ---
    int r_relitto, c_relitto;
    int lato_relitto = rand() % 4;

    switch (lato_relitto) {
        case 0: // Lato in alto
            r_relitto = 0;
            c_relitto = rand() % DIM_MAPPA;
            break;

        case 1: // Lato in basso
            r_relitto = DIM_MAPPA - 1;
            c_relitto = rand() % DIM_MAPPA;
            break;

        case 2: // Lato a sinistra
            r_relitto = rand() % DIM_MAPPA;
            c_relitto = 0;
            break;

        case 3: // Lato a destra
            r_relitto = rand() % DIM_MAPPA;
            c_relitto = DIM_MAPPA - 1;
            break;
    }
    mappa[r_relitto][c_relitto].tipo = RELITTO;



    // --- POSIZIONAMENTO FARO SUL BORDO ---
    int r_faro, c_faro;
    do {
        int lato_faro = rand() % 4;

        switch (lato_faro) {
            case 0: // Lato in alto
                r_faro = 0;
                c_faro = rand() % DIM_MAPPA;
                break;

            case 1: // Lato in basso
                r_faro = DIM_MAPPA - 1;
                c_faro = rand() % DIM_MAPPA;
                break;

            case 2: // Lato a sinistra
                r_faro = rand() % DIM_MAPPA;
                c_faro = 0;
                break;

            case 3: // Lato a destra
                r_faro = rand() % DIM_MAPPA;
                c_faro = DIM_MAPPA - 1;
                break;
        }

    } while (r_faro == r_relitto && c_faro == c_relitto);    // Ripete finché il Faro non capita in una casella diversa dal Relitto
    mappa[r_faro][c_faro].tipo = FARO;



    // --- POSIZIONAMENTO GROTTA ---
    int r_grotta, c_grotta;
  
    do {
        r_grotta = (rand() % 7) + 1;
        c_grotta = (rand() % 7) + 1;
    } while (abs(r_grotta - RIGA_ACCAMPAMENTO) + abs(c_grotta - COL_ACCAMPAMENTO) < 3);
    mappa[r_grotta][c_grotta].tipo = GROTTA;

 


    // ---  POSIZIONAMENTO TANA ---
    int r_tana, c_tana;

     do {
        r_tana = (rand() % 7) + 1;
        c_tana = (rand() % 7) + 1;
    } while ((abs(r_tana - RIGA_ACCAMPAMENTO) + abs(c_tana - COL_ACCAMPAMENTO) < 3) ||   (r_tana == r_grotta && c_tana == c_grotta)); 
                                                     // estrae fino a che non è diverso dalla Grotta ( evita sovrapposizioni)
    mappa[r_tana][c_tana].tipo = TANA;





    // --- CONTROLLO E FORZATURA DELLA SORGENTE ---
    bool sorgente_presente = false;

    // Scansioniamo la mappa per vedere se il dado ha già creato almeno una Sorgente
    for (int i = 0; i < DIM_MAPPA && !sorgente_presente; i++) {
        for (int j = 0; j < DIM_MAPPA; j++) {
            if (mappa[i][j].tipo == SORGENTE) {
                sorgente_presente = true;
                break;
            }
        }
    }

    // Se non c'è nessuna sorgente, ne posizioniamo una in una casella interna libera
    if (!sorgente_presente) {
        int r_sorg, c_sorg;
        do {
            r_sorg = (rand() % 7) + 1;
            c_sorg = (rand() % 7) + 1;
        } while ((r_sorg == RIGA_ACCAMPAMENTO && c_sorg == COL_ACCAMPAMENTO) ||
                 (r_sorg == r_grotta && c_sorg == c_grotta) ||
                 (r_sorg == r_tana && c_sorg == c_tana));

        mappa[r_sorg][c_sorg].tipo = SORGENTE;
    }




}





