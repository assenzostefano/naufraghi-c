#ifndef MAPPA_H
#define MAPPA_H

#include <stdbool.h>

// Costanti:
#define DIM_MAPPA 9
#define RIGA_ACCAMPAMENTO 4
#define COL_ACCAMPAMENTO 4
#define MAX_PASSI_SPEDIZIONE 8


// Stato Casella:
typedef enum{

    CASELLA_NASCOSTA,
    CASELLA_RIVELATA,
    CASELLA_VISITATA
}StatoCasella;


// Tipo Terreno:
typedef enum{

    ACCAMPAMENTO,
    SPIAGGIA,
    FORESTA,
    PALUDE,
    COLLINA,
    SORGENTE,
    SENTIERO,
    RELITTO,
    GROTTA,
    TANA,
    FARO
}TipoTerreno;


// Struttura della casella
typedef struct {

    StatoCasella stato;
    TipoTerreno tipo;
}Casella;



// Dichiarazioni Funzioni
void genera_mappa(Casella mappa[DIM_MAPPA][DIM_MAPPA]);

void stampa_mappa(Casella mappa[DIM_MAPPA][DIM_MAPPA],int pos_r, int pos_c, bool in_spedizione);

void rivela_collina(Casella mappa[DIM_MAPPA][DIM_MAPPA],int r, int c);

void rivela_sentieri_ricorsivo(Casella mappa[DIM_MAPPA][DIM_MAPPA], int r, int c);
void rivela_sentieri(Casella mappa[DIM_MAPPA][DIM_MAPPA], int r, int c);

#endif
