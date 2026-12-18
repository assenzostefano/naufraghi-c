/**
 * @file partita.h
 * @brief Gestione partita
*/

#ifndef NAUFRAGHI_C_PARTITA_H
#define NAUFRAGHI_C_PARTITA_H
#include "../comune/tipi.h"

/**
 * @brief Inizializza lo stato di una nuova partita.
 *
 * Imposta il giorno iniziale e gli altri campi della partita, inizializza
 * squadra, magazzino, attrezzi e oggetti del faro, genera la mappa e aggiunge
 * quattro naufraghi con 10 punti salute ciascuno.
 *
 * @param[out] p Partita da inizializzare.
 * @retval true La partita è stata inizializzata.
 * @retval false @p p è @c NULL oppure non è stato possibile inizializzare
 *               una componente della partita o aggiungere i naufraghi.
 *
 * @par Esempio
 * @code{.c}
 * Partita partita;
 *
 * if (inizializza_partita(&partita)) {
 *     printf("Partita inizializzata.\n");
 * } else {
 *     printf("Impossibile inizializzare la partita.\n");
 * }
 * @endcode
*/
bool inizializza_partita(Partita *p);

/**
 * @brief Verifica se la partita è terminata con una sconfitta.
 *
 * Se la partita è in corso, la considera persa quando la squadra non ha
 * naufraghi oppure il giorno supera il limite di 30. Negli altri casi
 * aggiorna lo stato della partita e restituisce l'esito.
 *
 * @param[in, out] p Partita di cui verificare lo stato.
 * @retval true La partita è persa.
 * @retval false @p p è @c NULL, la partita non è persa oppure è terminata
 *               con uno stato diverso dalla sconfitta.
 *
 * @par Esempio
 * @code{.c}
 * Partita partita = {0};
 *
 * if (game_over(&partita)) {
 *     printf("La partita è persa.\n");
 * }
 * @endcode
*/
bool game_over(Partita *p);

#endif //NAUFRAGHI_C_PARTITA_H