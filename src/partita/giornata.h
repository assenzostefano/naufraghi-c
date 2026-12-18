#ifndef NAUFRAGHI_C_GIORNATA_H
#define NAUFRAGHI_C_GIORNATA_H

#include "../comune/tipi.h"

bool fase_sera(Partita *p);
bool riposo(Partita *p);

/**
 * @brief Mostra il menu del laboratorio e gestisce l'azione scelta.
 *
 * Permette di costruire oggetti, preparare o usare un infuso di erbe.
 * Le operazioni modificano le risorse, gli attrezzi o la salute della
 * partita in base alla scelta. Scegliendo di tornare all'accampamento,
 * la funzione restituisce @c false senza completare un'azione.
 *
 * @param[in, out] p Partita su cui applicare l'azione del laboratorio.
 * @retval true L'azione scelta è stata completata.
 * @retval false @p p è @c NULL, la scelta non è valida, mancano risorse
 *               o naufraghi necessari, oppure si è scelto di tornare
 *               all'accampamento.
 *
 * @par Esempio
 * @code{.c}
 * Partita partita = {0};
 * partita.magazzino.legna = 2;
 *
 * printf("Scegli 1 per costruire una corda.\n");
 * if (gestisci_laboratorio(&partita)) {
 *     printf("Azione completata.\n");
 * } else {
 *     printf("Azione non completata.\n");
 * }
 * @endcode
 *
 * @see gestisci_raccolta(), riposo()
*/
bool gestisci_laboratorio(Partita *p);
//Naufrago * scelta_naufrago(Squadra *s);


bool gestisci_spedizione(Partita *p);
bool gestisci_raccolta(Partita *p);
bool scopri_sorgente(Partita *p);

#endif //NAUFRAGHI_C_GIORNATA_H
