#ifndef NAUFRAGHI_C_NAUFRAGHI_H
#define NAUFRAGHI_C_NAUFRAGHI_H

#include "tipi.h"

typedef struct Candidato {
    Naufrago* naufrago;
    struct Candidato *next;
} Candidato;

void inizializza_squadra(Squadra *p);
bool aggiungi_naufrago(Squadra *s, int salute);
bool rimuovi_naufrago(Squadra *s, int identificativo);
Naufrago *trova_naufrago(Squadra *s, int identificativo);
bool gestisci_consumo_squadra(Magazzino *p, Squadra *s, Attrezzi *a);
bool gestisci_riposo_squadra(Squadra *s);
Candidato * lista_naufraghi_spedizione(Squadra *s);
bool mostraNaufraghi_user(const Squadra *s);

#endif //NAUFRAGHI_C_NAUFRAGHI_H
