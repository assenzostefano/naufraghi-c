#ifndef NAUFRAGHI_DADO_H
#define NAUFRAGHI_DADO_H

/* Inizializzare una volta all'avvio, prima di qualsiasi tiro. */
void inizializzaDado(void);

/* Restituisce un intero uniforme nell'intervallo inclusivo [1, max]. */
int tiraDado(int max);

#endif
