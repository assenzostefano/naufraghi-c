#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#include "mappa.h"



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

                rivelata_sentieri_ricorsivo(mappa, nr, nc);
                
            }
        }
    }
}



void esegui_spedizione(Casella mappa[DIM_MAPPA][DIM_MAPPA]) {
    int pos_r = RIGA_ACCAMPAMENTO;
    int pos_c = COL_ACCAMPAMENTO;
    int passi = 0;
    bool spedizione_attiva = true;
    char comando;

    printf("\n=== INIZIO SPEDIZIONE ===\n");

    while (passi < MAX_PASSI_SPEDIZIONE && spedizione_attiva) {
        // stampa della mappa con # sulla posizione attuale

        stampa_mappa(mappa, pos_r, pos_c, true);

        printf("Passi effettuati: %d / %d\n", passi, MAX_PASSI_SPEDIZIONE);
        printf("Seleziona una direzione di marcia (w/a/s/d, oppure r per rientrare): ");
        scanf(" %c", &comando);

        // comando 'r': rientro immediato all'Accampamento 
        if (comando == 'r' || comando == 'R') {
            printf("Ritorni all'accampamento.\n");
            spedizione_attiva = false;
            continue;
        }

        int nuova_r = pos_r;
        int nuova_c = pos_c;

        switch (comando) {
            case 'w': case 'W': nuova_r--; break;
            case 's': case 'S': nuova_r++; break;
            case 'a': case 'A': nuova_c--; break;
            case 'd': case 'D': nuova_c++; break;
            default:
                printf("Comando non valido! Usa w, a, s, d oppure r.\n");
                continue;
        }

        // controllo dei bordi della mappa 
        if (nuova_r < 0 || nuova_r >= DIM_MAPPA || nuova_c < 0 || nuova_c >= DIM_MAPPA) {
            printf("Non puoi uscire dalla mappa! Scegli un'altra direzione.\n");
            continue;
        }

        // aggiornamento posizione e passi
        pos_r = nuova_r;
        pos_c = nuova_c;
        passi++;

        // controllo se il naufrago e' tornato manualmente sulla casella Accampamento 
        if (pos_r == RIGA_ACCAMPAMENTO && pos_c == COL_ACCAMPAMENTO) {
            printf("Ritorni all'accampamento.\n");
            spedizione_attiva = false;
            continue;
        }

        // verifica prima visita e aggiornamento stato a CASELLA_VISITATA
        bool prima_visita = (mappa[pos_r][pos_c].stato != CASELLA_VISITATA);
        mappa[pos_r][pos_c].stato = CASELLA_VISITATA;

        // effetti dei terreni e dei luoghi speciali 
        switch (mappa[pos_r][pos_c].tipo) {
            case COLLINA:
                if (prima_visita) {
                    printf("Sei salito su una Collina! Vengono rivelate le 8 caselle adiacenti.\n");
                    rivela_collina(mappa, pos_r, pos_c);
                }
                break;

            case SENTIERO:
                if (prima_visita) {
                    printf("Hai visitato un sentiero. Ti viene rivelato il percorso.\n");
                    rivela_sentieri_ricorsivo(mappa, pos_r, pos_c);
                }
                break;

            case SPIAGGIA:
                if (prima_visita) {
                    // ---> [AGGANCIO TABELLA 4 - SPIAGGIA]:
                 
                }
                break;

            case FORESTA:
                if (prima_visita) {
                    // ---> [AGGANCIO TABELLA 5 - FORESTA]:
              
                }
                break;

            case PALUDE:
                if (prima_visita) {
                    // ---> [AGGANCIO TABELLA 3 - PALUDE]:
              
                }
                break;

            case SORGENTE:
                if (prima_visita) {
                    // ---> [AGGANCIO TABELLA 3 - SORGENTE]:
        
                }
                break;

            case RELITTO:
                // ---> [AGGANCIO SEZ. 4.6 - RELITTO]:
        
                break;

            case GROTTA:
                // ---> [AGGANCIO SEZ. 4.6 - GROTTA DI CORALLO]:
      
                break;

            case TANA:
                // ---> [AGGANCIO SEZ. 4.6 - TANA DEL GIAGUARO]:
        
                break;

            case FARO:
                // ---> [AGGANCIO SEZ. 4.7 - MISSIONE FINALE FARO]:

                break;

            default:
                break;
        }

        // ---> [AGGANCIO MORTE / FINE PARTITA]:
  
    }

    // rientro automatico al termine degli 8 passi 
    if (passi == MAX_PASSI_SPEDIZIONE && spedizione_attiva) {
        printf("\nHai terminato gli %d passi. Rientro automatico all'accampamento.\n", MAX_PASSI_SPEDIZIONE);
    }

    // Stampa finale della mappa senza il simbolo #
    stampa_mappa(mappa, RIGA_ACCAMPAMENTO, COL_ACCAMPAMENTO, false);
}