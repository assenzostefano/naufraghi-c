#ifndef TIPI_H
#define TIPI_H

#include <stdbool.h>

#include "../mappa/mappa.h"

typedef enum Stato_Partita {
    PARTITA_IN_CORSO,
    PARTITA_VINTA,
    PARTITA_PERSA,
    PARTITA_ABBANDONATA,
} Stato_Partita;

typedef struct Naufrago {
    int identificativo;
    int salute;
    struct Naufrago *next;
} Naufrago;

typedef struct Squadra {
    Naufrago *testa;
    Naufrago *coda;
    int numero_naufraghi;
    int prossimo_naufrago;
} Squadra;

typedef struct Magazzino {
    int cibo;
    int acqua;
    int legna;
    int corda;
    int infusi_erbe;
} Magazzino;

typedef struct Attrezzi {
    bool rete_pesci;
    bool cisterna;
} Attrezzi;

typedef struct Oggetti_Faro {
    bool olio_lampada;
    bool lente_faro;
    bool chiave_faro;
} Oggetti_Faro;

typedef struct Partita {
    int giorno;
    int tentativi;
    int numeri[4];
    bool sorgente_scoperta;
    Stato_Partita stato_partita;
    Squadra squadra;
    Magazzino magazzino;
    Attrezzi attrezzi;
    Oggetti_Faro oggetti_faro;
    Casella mappa[DIM_MAPPA][DIM_MAPPA];
} Partita;

#endif
