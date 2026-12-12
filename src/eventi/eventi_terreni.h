#ifndef NAUFRAGHI_EVENTI_TERRENI_H
#define NAUFRAGHI_EVENTI_TERRENI_H

#include "../comune/tipi.h"

typedef enum EsitoEvento {
    EVENTO_CONTINUA,
    EVENTO_NAUFRAGO_MORTO,
    EVENTO_ERRORE
} EsitoEvento;

/* Gli eventi che uccidono l'esploratore lo rimuovono dalla squadra. */
EsitoEvento attivaEventoForesta(Partita *p, Naufrago *n);
EsitoEvento attivaEventoSpiaggia(Partita *p, Naufrago *n);
EsitoEvento attivaEventoPalude(Partita *p, Naufrago *n);
EsitoEvento attivaEventoSorgente(Partita *p);

/* Luoghi speciali: ripetere l'evento se il luogo non è ancora completato. */
EsitoEvento eventoRelittoNave(Partita *p, Naufrago *n);
EsitoEvento eventoGrottaDiCorallo(Partita *p, Naufrago *n);

#endif
