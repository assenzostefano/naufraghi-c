/**
 * @file controllo_spedizione.h
 * @brief Gestione controllo spedizioni
*/

#ifndef NAUFRAGHI_CONTROLLO_SPEDIZIONE_H
#define NAUFRAGHI_CONTROLLO_SPEDIZIONE_H

#include "../comune/tipi.h"

/**
 * @brief Avvia una spedizione con un naufrago della squadra.
 *
 * Permette di esplorare la mappa usando i comandi W, A, S e D, oppure di
 * rientrare con R. La spedizione termina al rientro, dopo il numero massimo
 * di passi, se il naufrago muore o quando viene completata la missione del
 * faro. Al termine mostra la mappa dall'accampamento.
 *
 * @param[in, out] p Partita in cui svolgere la spedizione.
 * @param[in, out] n Naufrago della squadra che parte per la spedizione;
 *                   deve avere almeno 3 punti salute.
 * @retval true La spedizione è stata avviata e gestita.
 * @retval false @p p o @p n è @c NULL, il naufrago non appartiene alla
 *               squadra oppure ha meno di 3 punti salute.
 *
 * @par Esempio
 * @code{.c}
 * Naufrago *naufrago = trova_naufrago(&partita.squadra, identificativo);
 *
 * if (esegui_spedizione_partita(&partita, naufrago)) {
 *     printf("Spedizione terminata.\n");
 * }
 * @endcode
*/
bool esegui_spedizione_partita(Partita *p, Naufrago *n);

#endif
