#ifndef TIPI_H
#define TIPI_H

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
typedef enum Stato_Partita {
    PARTITA_IN_CORSO,
    PARTITA_VINTA,
    PARTITA_PERSA,
} Stato_Partita;

typedef struct Naufrago {
    int id;
    int vita;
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
} Magazzino;

typedef struct Attrezzi {
    int infuso_erbe;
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
    Stato_Partita stato_partita;
    Squadra squadra;
    Magazzino magazzino;
    Attrezzi attrezzi;
    Oggetti_Faro oggetti_faro;
} Partita;

typedef struct Animale {
    const char *nome; 
    int danno;        
    int cf;   
    int cibo;        
} Animale;

#endif