#ifndef NAUFRAGHI_C_NAUFRAGHI_H
#define NAUFRAGHI_C_NAUFRAGHI_H

#include "../comune/tipi.h"

typedef struct Candidato {
    Naufrago* naufrago;
    struct Candidato *next;
} Candidato;

void inizializza_squadra(Squadra *p);
void libera_squadra(Squadra *s);
bool aggiungi_naufrago(Squadra *s, int salute);
bool rimuovi_naufrago(Squadra *s, int identificativo);
Naufrago *trova_naufrago(Squadra *s, int identificativo);
bool gestisci_consumo_squadra(Magazzino *p, Squadra *s, Attrezzi *a);
bool gestisci_riposo_squadra(Squadra *s);
Candidato * lista_naufraghi_spedizione(Squadra *s);
bool lista_naufraghi_spedizione_esito(Squadra *s, Candidato **lista);
bool mostraNaufraghi_user(const Squadra *s);

#endif //NAUFRAGHI_C_NAUFRAGHI_H
