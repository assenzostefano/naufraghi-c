#ifndef NAUFRAGHI_C_NAUFRAGHI_H
#define NAUFRAGHI_C_NAUFRAGHI_H

#include "tipi.h"

void inizializza_squadra(Squadra *p);
bool aggiungi_naufrago(Squadra *s, int salute);
bool rimuovi_naufrago(Squadra *s, int identificativo);
bool gestisci_consumo_squadra(Magazzino *p, Squadra *s, Attrezzi *a);

#endif //NAUFRAGHI_C_NAUFRAGHI_H
