/**
* @file faro.h
 * @brief Gestione faro
*/

#ifndef NAUFRAGHI_C_FARO_H
#define NAUFRAGHI_C_FARO_H

#include "../comune/tipi.h"

/**
 * @brief Verifica se la partita soddisfa i requisiti per la missione del faro.
 *
 * I requisiti sono il possesso di olio per la lampada, lente e chiave
 * del faro, oltre ad almeno 10 unità di legna nel magazzino.
 *
 * @param[in] p Partita di cui verificare i requisiti.
 * @retval true Tutti i requisiti sono soddisfatti.
 * @retval false @p p è @c NULL oppure manca almeno un requisito.
 *
 * @par Esempio
 * @code{.c}
 * Partita partita = {0};
 * partita.oggetti_faro.olio_lampada = true;
 * partita.oggetti_faro.lente_faro = true;
 * partita.oggetti_faro.chiave_faro = true;
 * partita.magazzino.legna = 10;
 *
 * if (verifica_requisiti_faro(&partita)) {
 *     printf("Puoi tentare la missione del faro.\n");
 * } else {
 *     printf("Mancano i requisiti per la missione.\n");
 * }
 * @endcode
 *
 * @see missione_faro()
*/
bool verifica_requisiti_faro(const Partita *p);

/**
 * @brief Avvia la missione per riattivare il faro.
 *
 * Verifica che siano presenti i tre oggetti del faro e almeno 10 unità
 * di legna. Genera la combinazione segreta e chiede al giocatore di
 * indovinarla entro 8 tentativi.
 *
 * Se il giocatore indovina la combinazione, imposta lo stato della partita
 * a @c PARTITA_VINTA. Se esaurisce i tentativi, consuma 10 unità di legna.
 *
 * @param[in, out] p Partita in cui svolgere la missione.
 * @retval true La missione è terminata, per vittoria o per esaurimento
 *              dei tentativi.
 * @retval false @p p è @c NULL, mancano i requisiti oppure l'input viene
 *               interrotto.
 *
 * @note Se l'input viene interrotto, la missione termina senza consumare
 *       legna; il numero di tentativi effettuati resta in @c p->tentativi.
 *
 * @par Esempio
 * @code{.c}
 * Partita partita = {0};
 * partita.oggetti_faro.olio_lampada = true;
 * partita.oggetti_faro.lente_faro = true;
 * partita.oggetti_faro.chiave_faro = true;
 * partita.magazzino.legna = 10;
 *
 * if (missione_faro(&partita)) {
 *     if (partita.stato_partita == PARTITA_VINTA) {
 *         printf("Il faro è stato riattivato!\n");
 *     } else {
 *         printf("La missione è terminata senza vittoria.\n");
 *     }
 * } else {
 *     printf("Missione non avviata o input interrotto.\n");
 * }
 * @endcode
 *
 * @see verifica_requisiti_faro()
*/
bool missione_faro(Partita *p);

#endif //NAUFRAGHI_C_FARO_H