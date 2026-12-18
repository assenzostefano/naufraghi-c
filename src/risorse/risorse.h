/**
 * @file risorse.h
 * @brief Gestione risorse
*/

#ifndef NAUFRAGHI_C_RISORSE_H
#define NAUFRAGHI_C_RISORSE_H

#include "../comune/tipi.h"

/**
 * @brief Inizializza il magazzino con le risorse iniziali.
 *
 * Imposta cibo e acqua a 8 unità e legna, corda e infusi di erbe a 0.
 *
 * @param[out] p Magazzino da inizializzare.
 * @retval true Il magazzino è stato inizializzato.
 * @retval false @p p è @c NULL.
 *
 * @par Esempio
 * @code{.c}
 * Magazzino magazzino;
 *
 * if (inizializza_magazzino(&magazzino)) {
 *     printf("Cibo iniziale: %d\n", magazzino.cibo);
 * }
 * @endcode
*/
bool inizializza_magazzino(Magazzino *p);

/**
 * @brief Aggiunge cibo al magazzino.
 *
 * @param[in, out] p Magazzino a cui aggiungere il cibo.
 * @param[in] quantita Quantità positiva di cibo da aggiungere.
 * @retval true Il cibo è stato aggiunto.
 * @retval false @p p è @c NULL, la quantità non è positiva oppure
 *               l'aggiunta causerebbe un overflow.
 *
 * @par Esempio
 * @code{.c}
 * Magazzino magazzino = {0};
 *
 * if (aggiungi_cibo(&magazzino, 3)) {
 *     printf("Cibo disponibile: %d\n", magazzino.cibo);
 * }
 * @endcode
*/
bool aggiungi_cibo(Magazzino *p, int quantita);

/**
 * @brief Aggiunge acqua al magazzino.
 *
 * @param[in, out] p Magazzino a cui aggiungere l'acqua.
 * @param[in] quantita Quantità positiva di acqua da aggiungere.
 * @retval true L'acqua è stata aggiunta.
 * @retval false @p p è @c NULL, la quantità non è positiva oppure
 *               l'aggiunta causerebbe un overflow.
 *
 * @par Esempio
 * @code{.c}
 * Magazzino magazzino = {0};
 *
 * if (aggiungi_acqua(&magazzino, 3)) {
 *     printf("Acqua disponibile: %d\n", magazzino.acqua);
 * }
 * @endcode
*/
bool aggiungi_acqua(Magazzino *p, int quantita);

/**
 * @brief Aggiunge legna al magazzino.
 *
 * @param[in, out] p Magazzino a cui aggiungere la legna.
 * @param[in] quantita Quantità positiva di legna da aggiungere.
 * @retval true La legna è stata aggiunta.
 * @retval false @p p è @c NULL, la quantità non è positiva oppure
 *               l'aggiunta causerebbe un overflow.
 *
 * @par Esempio
 * @code{.c}
 * Magazzino magazzino = {0};
 *
 * if (aggiungi_legna(&magazzino, 3)) {
 *     printf("Legna disponibile: %d\n", magazzino.legna);
 * }
 * @endcode
*/
bool aggiungi_legna(Magazzino *p, int quantita);

/**
 * @brief Aggiunge corda al magazzino.
 *
 * @param[in, out] p Magazzino a cui aggiungere la corda.
 * @param[in] quantita Quantità positiva di corda da aggiungere.
 * @retval true La corda è stata aggiunta.
 * @retval false @p p è @c NULL, la quantità non è positiva oppure
 *               l'aggiunta causerebbe un overflow.
 *
 * @par Esempio
 * @code{.c}
 * Magazzino magazzino = {0};
 *
 * if (aggiungi_corda(&magazzino, 1)) {
 *     printf("Corda disponibile: %d\n", magazzino.corda);
 * }
 * @endcode
*/
bool aggiungi_corda(Magazzino *p, int quantita);

/**
 * @brief Consuma cibo dal magazzino.
 *
 * @param[in, out] p Magazzino da cui consumare il cibo.
 * @param[in] quantita Quantità positiva di cibo da consumare.
 * @retval true La quantità di cibo è stata sottratta dal magazzino.
 * @retval false @p p è @c NULL, la quantità non è positiva oppure il
 *               magazzino non contiene cibo sufficiente.
 *
 * @par Esempio
 * @code{.c}
 * Magazzino magazzino = {0};
 * magazzino.cibo = 5;
 *
 * if (consuma_cibo(&magazzino, 2)) {
 *     printf("Cibo rimasto: %d\n", magazzino.cibo);
 * }
 * @endcode
*/
bool consuma_cibo(Magazzino *p, int quantita);

/**
 * @brief Consuma acqua dal magazzino.
 *
 * @param[in, out] p Magazzino da cui consumare l'acqua.
 * @param[in] quantita Quantità positiva di acqua da consumare.
 * @retval true La quantità di acqua è stata sottratta dal magazzino.
 * @retval false @p p è @c NULL, la quantità non è positiva oppure il
 *               magazzino non contiene acqua sufficiente.
 *
 * @par Esempio
 * @code{.c}
 * Magazzino magazzino = {0};
 * magazzino.acqua = 5;
 *
 * if (consuma_acqua(&magazzino, 2)) {
 *     printf("Acqua rimasta: %d\n", magazzino.acqua);
 * }
 * @endcode
*/
bool consuma_acqua(Magazzino *p, int quantita);

/**
 * @brief Consuma legna dal magazzino.
 *
 * @param[in, out] p Magazzino da cui consumare la legna.
 * @param[in] quantita Quantità positiva di legna da consumare.
 * @retval true La quantità di legna è stata sottratta dal magazzino.
 * @retval false @p p è @c NULL, la quantità non è positiva oppure il
 *               magazzino non contiene legna sufficiente.
 *
 * @par Esempio
 * @code{.c}
 * Magazzino magazzino = {0};
 * magazzino.legna = 5;
 *
 * if (consuma_legna(&magazzino, 2)) {
 *     printf("Legna rimasta: %d\n", magazzino.legna);
 * }
 * @endcode
*/
bool consuma_legna(Magazzino *p, int quantita);

/**
 * @brief Consuma corda dal magazzino.
 *
 * @param[in, out] p Magazzino da cui consumare la corda.
 * @param[in] quantita Quantità positiva di corda da consumare.
 * @retval true La quantità di corda è stata sottratta dal magazzino.
 * @retval false @p p è @c NULL, la quantità non è positiva oppure il
 *               magazzino non contiene corda sufficiente.
 *
 * @par Esempio
 * @code{.c}
 * Magazzino magazzino = {0};
 * magazzino.corda = 3;
 *
 * if (consuma_corda(&magazzino, 1)) {
 *     printf("Corda rimasta: %d\n", magazzino.corda);
 * }
 * @endcode
*/
bool consuma_corda(Magazzino *p, int quantita);

/**
 * @brief Aggiunge infusi di erbe al magazzino.
 *
 * @param[in, out] p Magazzino a cui aggiungere gli infusi.
 * @param[in] quantita Quantità positiva di infusi da aggiungere.
 * @retval true Gli infusi sono stati aggiunti.
 * @retval false @p p è @c NULL, la quantità non è positiva oppure
 *               l'aggiunta causerebbe un overflow.
 *
 * @par Esempio
 * @code{.c}
 * Magazzino magazzino = {0};
 *
 * if (aggiungi_infuso_erbe(&magazzino, 1)) {
 *     printf("Infusi disponibili: %d\n", magazzino.infusi_erbe);
 * }
 * @endcode
*/
bool aggiungi_infuso_erbe(Magazzino *p, int quantita);

/**
 * @brief Consuma infusi di erbe dal magazzino.
 *
 * @param[in, out] p Magazzino da cui consumare gli infusi.
 * @param[in] quantita Quantità positiva di infusi da consumare.
 * @retval true Gli infusi sono stati sottratti dal magazzino.
 * @retval false @p p è @c NULL, la quantità non è positiva oppure il
 *               magazzino non contiene infusi sufficienti.
 *
 * @par Esempio
 * @code{.c}
 * Magazzino magazzino = {0};
 * magazzino.infusi_erbe = 2;
 *
 * if (consuma_infuso_erbe(&magazzino, 1)) {
 *     printf("Infusi rimasti: %d\n", magazzino.infusi_erbe);
 * }
 * @endcode
*/
bool consuma_infuso_erbe(Magazzino *p, int quantita);

/**
 * @brief Mostra a schermo le risorse presenti nel magazzino.
 *
 * Stampa le quantità di cibo, acqua, legna, corda e infusi di erbe.
 *
 * @param[in] p Magazzino di cui mostrare il contenuto.
 * @retval true Il contenuto è stato mostrato.
 * @retval false @p p è @c NULL.
 *
 * @par Esempio
 * @code{.c}
 * Magazzino magazzino = {0};
 *
 * if (!mostraMagazzino(&magazzino)) {
 *     printf("Impossibile mostrare il magazzino.\n");
 * }
 * @endcode
*/
bool mostraMagazzino(const Magazzino *p);

/**
 * @brief Inizializza gli attrezzi.
 *
 * Imposta la rete da pesca e la cisterna come non ancora disponibili.
 *
 * @param[out] a Struttura degli attrezzi da inizializzare.
 * @retval true Gli attrezzi sono stati inizializzati.
 * @retval false @p a è @c NULL.
 *
 * @par Esempio
 * @code{.c}
 * Attrezzi attrezzi;
 *
 * if (inizializza_attrezzi(&attrezzi)) {
 *     printf("Rete da pesca disponibile: %s\n",
 *            attrezzi.rete_pesci ? "sì" : "no");
 * }
 * @endcode
*/
bool inizializza_attrezzi(Attrezzi *a);

/**
 * @brief Aggiunge una rete da pesca agli attrezzi.
 *
 * Imposta a @c true il flag della rete da pesca.
 *
 * @param[in, out] a Attrezzi a cui aggiungere la rete.
 * @retval true Il flag della rete da pesca è stato impostato.
 * @retval false @p a è @c NULL.
 *
 * @par Esempio
 * @code{.c}
 * Attrezzi attrezzi = {0};
 *
 * if (aggiungi_rete_pesci(&attrezzi)) {
 *     printf("Rete da pesca disponibile: %s\n",
 *            attrezzi.rete_pesci ? "sì" : "no");
 * }
 * @endcode
*/
bool aggiungi_rete_pesci(Attrezzi *a);

/**
 * @brief Aggiunge una cisterna agli attrezzi.
 *
 * Imposta a @c true il flag della cisterna.
 *
 * @param[in, out] a Attrezzi a cui aggiungere la cisterna.
 * @retval true Il flag della cisterna è stato impostato.
 * @retval false @p a è @c NULL.
 *
 * @par Esempio
 * @code{.c}
 * Attrezzi attrezzi = {0};
 *
 * if (aggiungi_cisterna(&attrezzi)) {
 *     printf("Cisterna disponibile: %s\n",
 *            attrezzi.cisterna ? "sì" : "no");
 * }
 * @endcode
*/
bool aggiungi_cisterna(Attrezzi *a);

/**
 * @brief Restituisce il puntatore agli attrezzi senza modificarli.
 *
 * @param[in] a Attrezzi da restituire.
 * @return Lo stesso puntatore @p a, oppure @c NULL se @p a è @c NULL.
 *
 * @par Esempio
 * @code{.c}
 * Attrezzi attrezzi = {0};
 * const Attrezzi *riferimento = mostraAttrezzi_dev(&attrezzi);
 *
 * if (riferimento != NULL) {
 *     printf("Rete da pesca disponibile: %s\n",
 *            riferimento->rete_pesci ? "sì" : "no");
 * }
 * @endcode
*/
const Attrezzi *mostraAttrezzi_dev(const Attrezzi *a);

/**
 * @brief Mostra a schermo gli attrezzi disponibili.
 *
 * Stampa se la rete da pesca e la cisterna sono disponibili.
 *
 * @param[in] a Attrezzi di cui mostrare lo stato.
 * @retval true Lo stato degli attrezzi è stato mostrato.
 * @retval false @p a è @c NULL.
 *
 * @par Esempio
 * @code{.c}
 * Attrezzi attrezzi = {0};
 *
 * if (!mostraAttrezzi_user(&attrezzi)) {
 *     printf("Impossibile mostrare gli attrezzi.\n");
 * }
 * @endcode
*/
bool mostraAttrezzi_user(const Attrezzi *a);

/**
 * @brief Inizializza gli oggetti necessari per il faro.
 *
 * Imposta olio della lampada, lente e chiave del faro come non disponibili.
 *
 * @param[out] o Struttura degli oggetti del faro da inizializzare.
 * @retval true Gli oggetti del faro sono stati inizializzati.
 * @retval false @p o è @c NULL.
 *
 * @par Esempio
 * @code{.c}
 * Oggetti_Faro oggetti;
 *
 * if (inizializza_oggetti_faro(&oggetti)) {
 *     printf("Olio della lampada disponibile: %s\n",
 *            oggetti.olio_lampada ? "sì" : "no");
 * }
 * @endcode
*/
bool inizializza_oggetti_faro(Oggetti_Faro *o);

/**
 * @brief Aggiunge l'olio della lampada agli oggetti del faro.
 *
 * Imposta a @c true il flag dell'olio della lampada.
 *
 * @param[in, out] o Oggetti del faro a cui aggiungere l'olio.
 * @retval true Il flag dell'olio è stato impostato.
 * @retval false @p o è @c NULL.
 *
 * @par Esempio
 * @code{.c}
 * Oggetti_Faro oggetti = {0};
 *
 * if (aggiungi_olio_lampada(&oggetti)) {
 *     printf("Olio disponibile: %s\n",
 *            oggetti.olio_lampada ? "sì" : "no");
 * }
 * @endcode
*/
bool aggiungi_olio_lampada(Oggetti_Faro *o);

/**
 * @brief Aggiunge la lente agli oggetti del faro.
 *
 * Imposta a @c true il flag della lente del faro.
 *
 * @param[in, out] o Oggetti del faro a cui aggiungere la lente.
 * @retval true Il flag della lente è stato impostato.
 * @retval false @p o è @c NULL.
 *
 * @par Esempio
 * @code{.c}
 * Oggetti_Faro oggetti = {0};
 *
 * if (aggiungi_lente_faro(&oggetti)) {
 *     printf("Lente disponibile: %s\n",
 *            oggetti.lente_faro ? "sì" : "no");
 * }
 * @endcode
*/
bool aggiungi_lente_faro(Oggetti_Faro *o);

/**
 * @brief Aggiunge la chiave agli oggetti del faro.
 *
 * Imposta a @c true il flag della chiave del faro.
 *
 * @param[in, out] o Oggetti del faro a cui aggiungere la chiave.
 * @retval true Il flag della chiave è stato impostato.
 * @retval false @p o è @c NULL.
 *
 * @par Esempio
 * @code{.c}
 * Oggetti_Faro oggetti = {0};
 *
 * if (aggiungi_chiave_faro(&oggetti)) {
 *     printf("Chiave disponibile: %s\n",
 *            oggetti.chiave_faro ? "sì" : "no");
 * }
 * @endcode
*/
bool aggiungi_chiave_faro(Oggetti_Faro *o);

/**
 * @brief Mostra a schermo gli oggetti disponibili per il faro.
 *
 * Stampa la disponibilità dell'olio della lampada, della lente e della chiave.
 *
 * @param[in] o Oggetti del faro di cui mostrare lo stato.
 * @retval true Lo stato degli oggetti è stato mostrato.
 * @retval false @p o è @c NULL.
 *
 * @par Esempio
 * @code{.c}
 * Oggetti_Faro oggetti = {0};
 *
 * if (!mostraOggettiFaro_user(&oggetti)) {
 *     printf("Impossibile mostrare gli oggetti del faro.\n");
 * }
 * @endcode
*/
bool mostraOggettiFaro_user(const Oggetti_Faro *o);

/**
 * @brief Costruisce una corda usando legna dal magazzino.
 *
 * Consuma 2 unità di legna e aggiunge 1 corda. Se non è possibile
 * aggiungere la corda, ripristina la quantità iniziale di legna.
 *
 * @param[in, out] m Magazzino da cui consumare la legna e in cui aggiungere
 *                   la corda.
 * @retval true La corda è stata costruita.
 * @retval false @p m è @c NULL, non ci sono almeno 2 unità di legna oppure
 *               non è possibile aggiungere la corda.
 *
 * @par Esempio
 * @code{.c}
 * Magazzino magazzino = {0};
 * magazzino.legna = 2;
 *
 * if (costruisci_corda(&magazzino)) {
 *     printf("Corde disponibili: %d\n", magazzino.corda);
 * }
 * @endcode
*/
bool costruisci_corda(Magazzino *m);

/**
 * @brief Prepara un infuso di erbe usando cibo dal magazzino.
 *
 * Consuma 2 unità di cibo e aggiunge 1 infuso. Se non è possibile
 * aggiungere l'infuso, ripristina la quantità iniziale di cibo.
 *
 * @param[in, out] m Magazzino da cui consumare il cibo e in cui aggiungere
 *                   l'infuso.
 * @retval true L'infuso è stato preparato.
 * @retval false @p m è @c NULL, non ci sono almeno 2 unità di cibo oppure
 *               non è possibile aggiungere l'infuso.
 *
 * @par Esempio
 * @code{.c}
 * Magazzino magazzino = {0};
 * magazzino.cibo = 2;
 *
 * if (prepara_infuso(&magazzino)) {
 *     printf("Infusi disponibili: %d\n", magazzino.infusi_erbe);
 * }
 * @endcode
*/
bool prepara_infuso(Magazzino *m);

/**
 * @brief Costruisce una rete da pesca.
 *
 * Consuma 2 unità di legna e 2 di corda, poi rende disponibile la rete.
 * Se la costruzione non riesce, la legna consumata viene ripristinata.
 *
 * @param[in, out] m Magazzino da cui consumare le risorse.
 * @param[in, out] a Attrezzi in cui registrare la rete costruita.
 * @retval true La rete da pesca è stata costruita.
 * @retval false @p m o @p a è @c NULL, la rete è già disponibile oppure
 *               il magazzino non contiene risorse sufficienti.
 *
 * @par Esempio
 * @code{.c}
 * Magazzino magazzino = {0};
 * magazzino.legna = 2;
 * magazzino.corda = 2;
 * Attrezzi attrezzi = {0};
 *
 * if (costruisci_rete_pesci(&magazzino, &attrezzi)) {
 *     printf("Rete da pesca costruita.\n");
 * }
 * @endcode
*/
bool costruisci_rete_pesci(Magazzino *m, Attrezzi *a);

/**
 * @brief Costruisce una cisterna.
 *
 * Consuma 4 unità di legna e 1 di corda, poi rende disponibile la cisterna.
 * Se la costruzione non riesce, la legna consumata viene ripristinata.
 *
 * @param[in, out] m Magazzino da cui consumare le risorse.
 * @param[in, out] a Attrezzi in cui registrare la cisterna costruita.
 * @retval true La cisterna è stata costruita.
 * @retval false @p m o @p a è @c NULL, la cisterna è già disponibile oppure
 *               il magazzino non contiene risorse sufficienti.
 *
 * @par Esempio
 * @code{.c}
 * Magazzino magazzino = {0};
 * magazzino.legna = 4;
 * magazzino.corda = 1;
 * Attrezzi attrezzi = {0};
 *
 * if (costruisci_cisterna(&magazzino, &attrezzi)) {
 *     printf("Cisterna costruita.\n");
 * }
 * @endcode
*/
bool costruisci_cisterna(Magazzino *m, Attrezzi *a);

#endif //NAUFRAGHI_C_RISORSE_H