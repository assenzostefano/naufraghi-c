
#ifndef NAUFRAGHI_C_MAGAZZINO_H
#define NAUFRAGHI_C_MAGAZZINO_H
#include "tipi.h"
#include <stdlib.h>

Magazzino *creaMagazzino(int cibo,int legna,int corde,int acqua);
bool aggiungi_cibo(Magazzino *p, int quantita);
bool aggiungi_acqua(Magazzino *p, int quantita);
bool aggiungi_legna(Magazzino *p, int quantita);
bool aggiungi_corda(Magazzino *p, int quantita);
bool consuma_cibo(Magazzino *p, int quantita);
bool consuma_acqua(Magazzino *p, int quantita);
bool consuma_legna(Magazzino *p, int quantita);
bool consuma_corda(Magazzino *p, int quantita);
void mostraMagazzino(Magazzino *m);
#endif //NAUFRAGHI_C_MAGAZZINO_H