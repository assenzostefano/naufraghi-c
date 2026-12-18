/**
 * @file giornata.h
 * @brief Gestione giornata
*/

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

dir_68cf22c9f4a523dc39e5da449b92396a.html

+142

dir_68cf22c9f4a523dc39e5da449b92396a.js

+6

dir_68cf22c9f4a523dc39e5da449b92396a_dep.map

+10

dir_68cf22c9f4a523dc39e5da449b92396a_dep.md5

+1

dir_68cf22c9f4a523dc39e5da449b92396a_dep.png

dir_7d71111c9ac4ca0fe588b78050337adb.html

+126

dir_7d71111c9ac4ca0fe588b78050337adb.js

+4

dir_7d71111c9ac4ca0fe588b78050337adb_dep.map

+4

dir_7d71111c9ac4ca0fe588b78050337adb_dep.md5

/**
 * @brief Seleziona un naufrago e avvia una spedizione.
 *
 * Mostra i naufraghi disponibili, acquisisce la scelta del giocatore
 * e avvia la spedizione con il naufrago selezionato.
 *
 * @param[in, out] p Partita in cui avviare la spedizione.
 * @retval true La spedizione è stata avviata.
 * @retval false @p p è @c NULL, non è stato selezionato un naufrago
 *               oppure la spedizione non è stata avviata.
 *
 * @par Esempio
 * @code{.c}
 * Partita partita = {0};
 *
 * if (gestisci_spedizione(&partita)) {
 *     printf("La spedizione è stata avviata.\n");
 * } else {
 *     printf("Impossibile avviare la spedizione.\n");
 * }
 * @endcode
*/
bool gestisci_spedizione(Partita *p);

/**
 * @brief Gestisce la raccolta di risorse da parte dei naufraghi idonei.
 *
 * Ogni naufrago con almeno 3 punti salute tira un dado: l'esito può
 * aggiungere legna, cibo o acqua al magazzino, oppure ridurre la sua
 * salute. Se è stata scoperta una sorgente, al termine vengono aggiunte
 * 2 unità d'acqua.
 *
 * @param[in, out] p Partita in cui effettuare la raccolta.
 * @retval true La raccolta è stata completata.
 * @retval false @p p è @c NULL, la squadra è vuota, nessun naufrago è
 *               idoneo oppure non è possibile aggiornare le risorse.
 *
 * @par Esempio
 * @code{.c}
 * Partita partita = {0};
 *
 * if (gestisci_raccolta(&partita)) {
 *     printf("Raccolta completata.\n");
 * } else {
 *     printf("Raccolta non completata.\n");
 * }
 * @endcode
*/
bool gestisci_raccolta(Partita *p);

/**
 * @brief Scopre la sorgente e aggiunge acqua al magazzino.
 *
 * Se la sorgente non è ancora stata scoperta, aggiunge 4 unità d'acqua
 * al magazzino e aggiorna lo stato della partita. Se è già stata
 * scoperta, non modifica la partita.
 *
 * @param[in, out] p Partita in cui scoprire la sorgente.
 * @retval true La sorgente è stata scoperta oppure lo era già.
 * @retval false @p p è @c NULL oppure non è possibile aggiungere acqua
 *               al magazzino.
 *
 * @par Esempio
 * @code{.c}
 * Partita partita = {0};
 *
 * if (scopri_sorgente(&partita)) {
 *     printf("Sorgente scoperta o già disponibile.\n");
 * } else {
 *     printf("Impossibile scoprire la sorgente.\n");
 * }
 * @endcode
*/
bool scopri_sorgente(Partita *p);

#endif //NAUFRAGHI_C_GIORNATA_H