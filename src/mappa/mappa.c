#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#include "mappa.h"

void rivela_sentieri_ricorsivo(Casella mappa[DIM_MAPPA][DIM_MAPPA], int r, int c);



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


void stampa_mappa(Casella mappa[DIM_MAPPA][DIM_MAPPA], int pos_r, int pos_c, bool in_spedizione){

    printf("Mappa dell'isola \n");

    for(int j=0; j<DIM_MAPPA; j++){

        printf("%d ",j);
    }
    printf("\n");

    for(int i=0; i<DIM_MAPPA; i++){

        printf("%d ",i);

        for(int j=0; j<DIM_MAPPA; j++){

            if(in_spedizione && i == pos_r && j == pos_c){

                printf("# ");

            }else if(mappa[i][j].stato == CASELLA_NASCOSTA){

                printf("? ");

            }else{

                char simbolo = '?';


                switch(mappa[i][j].tipo){

                    case ACCAMPAMENTO:
                        simbolo = 'A';
                        break;

                    case SPIAGGIA:
                        if(mappa[i][j].stato == CASELLA_RIVELATA){

                            simbolo='b';
                        }else{

                            simbolo='B';
                        }
                        break;

                    case FORESTA:
                        if(mappa[i][j].stato == CASELLA_RIVELATA){
                            simbolo = 'f';
                        }else{
                            simbolo = 'F';
                        }
                        break;

                    case PALUDE:
                        if(mappa[i][j].stato == CASELLA_RIVELATA){
                            simbolo = 'p';
                        }else{
                            simbolo = 'P';
                        }
                    break;

                    case COLLINA:
                        if(mappa[i][j].stato == CASELLA_RIVELATA){
                            simbolo = 'c';
                        }else{
                            simbolo = 'C';
                        }
                    break;

                    case SORGENTE:
                        if(mappa[i][j].stato == CASELLA_RIVELATA){
                            simbolo = 'o';
                        }else{
                            simbolo = 'O';
                        }
                    break;

                    case SENTIERO:
                        if(mappa[i][j].stato == CASELLA_RIVELATA){
                            simbolo = '-';
                        }else{
                            simbolo = '=';
                        }
                    break;

                    case RELITTO:
                        if(mappa[i][j].stato == CASELLA_RIVELATA){
                            simbolo = 'r';
                        }else{
                            simbolo = 'R';
                        }
                    break;

                    case GROTTA:
                        if(mappa[i][j].stato == CASELLA_RIVELATA){
                            simbolo = 'g';
                        }else{
                            simbolo = 'G';
                        }
                    break;

                    case TANA:
                        if(mappa[i][j].stato == CASELLA_RIVELATA){
                            simbolo = 't';
                        }else{
                            simbolo = 'T';
                        }
                    break;

                    case FARO:
                        if(mappa[i][j].stato == CASELLA_RIVELATA){
                            simbolo = 'l';
                        }else{
                            simbolo = 'L';
                        }
                    break;

                }
                printf("%c ",simbolo);
            }


        }
        printf("\n");
    }

    printf("\nLegenda: # naufrago | A Accampamento | b/B Spiaggia | f/F Foresta\n");
    printf("p/P Palude | c/C Collina | o/O Sorgente | -/= Sentiero\n");
    printf("r/R Relitto | g/G Grotta | t/T Tana | l/L Faro | ? nascosta\n\n");

}

void rivela_collina(Casella mappa[DIM_MAPPA][DIM_MAPPA],int r,int c){

    // Per rivelare le caselle intorno devo spostarmi in -1,0,+1 sia nelle righe che nelle colonne

    for(int dr= -1; dr <= 1; dr++){   // Spostamento nelle righe

        for(int dc = -1; dc <= 1; dc++){ // Spostamento nelle colonne

            if(dr == 0 && dc == 0) continue; // salto la collina stessa

            int nr = r + dr; // righe da considerare
            int nc = c + dc;  // colonne da considerare

            if(nr >= 0 && nr <DIM_MAPPA && nc>= 0 && nc < DIM_MAPPA){

                if(mappa[nr][nc].stato == CASELLA_NASCOSTA){

                    mappa[nr][nc].stato = CASELLA_RIVELATA;

                }
            }
        }
    }
}



void rivela_sentieri_ricorsivo(Casella mappa[DIM_MAPPA][DIM_MAPPA], int r,int c){


    int dr[4] = {-1,1,0,0};
    int dc[4] = {0,0,-1,1};


    for(int i=0; i<4; i++){

        int nr = r + dr[i];
        int nc = c + dc[i];

        if(nr >= 0 && nr < DIM_MAPPA && nc >= 0 && nc < DIM_MAPPA){

            if(mappa[nr][nc].tipo == SENTIERO && mappa[nr][nc].stato == CASELLA_NASCOSTA){

                mappa[nr][nc].stato = CASELLA_RIVELATA;

                rivela_sentieri_ricorsivo(mappa, nr, nc);

            }
        }
    }
}

void rivela_sentieri(Casella mappa[DIM_MAPPA][DIM_MAPPA], int r, int c) {
    rivela_sentieri_ricorsivo(mappa, r, c);
}

