#ifndef NAUFRAGHI_C_GIORNATA_H
#define NAUFRAGHI_C_GIORNATA_H

#include "../comune/tipi.h"

bool fase_sera(Partita *p);
bool riposo(Partita *p);
bool gestisci_laboratorio(Partita *p);
//Naufrago * scelta_naufrago(Squadra *s);
bool gestisci_spedizione(Partita *p);
bool gestisci_raccolta(Partita *p);
bool scopri_sorgente(Partita *p);

#endif //NAUFRAGHI_C_GIORNATA_H
