/**
 * @file naufraghi.h
 * @brief Gestione naufraghi
*/

#ifndef NAUFRAGHI_C_NAUFRAGHI_H
#define NAUFRAGHI_C_NAUFRAGHI_H

#include "../comune/tipi.h"

typedef struct Candidato {
    Naufrago* naufrago;
    struct Candidato *next;
} Candidato;

/**
 * @brief Inizializza una squadra vuota.
 *
 * Imposta la squadra come lista vuota: @c testa e @c coda a @c NULL,
 * nessun naufrago presente, e il prossimo identificativo assegnato
 * sarà 1.
 *
 * @param[out] s Puntatore alla squadra da inizializzare.
 *               Se è @c NULL la funzione non fa nulla.
 *
 * @warning Non chiamare la funzione su una squadra che contiene già dei naufraghi:
 *          i nodi esistenti non vengono liberati (memory leak).
 *          In quel caso usa prima libera_squadra().
 *
 * @see libera_squadra()
*/
void inizializza_squadra(Squadra *s);

/** @brief Libera tutti i naufraghi
 *
 * Scorre la lista e libera con @c free() ogni nodo @c Naufrago.
 *
 * Al termine la squadra è vuota (@c testa e @c coda a @c NULL,
 * @c numero_naufraghi a 0) e può essere riutilizzata.
 *
 * La struttura @c Squadra in sè non viene liberata.
 *
 * @param[in, out] s Puntatore alla squadra da svuotare.
 *                   Se è @c NULL la funzione non fa nulla.
 *
 * @note @c prossimo_naufrago non viene azzerato: i naufraghi aggiunti
 *          in seguito riceveranno identificativi successivi a quelli già usati.
 *
 * @warning Dopo la chiamata, ogni puntatore a un @c Naufrago della squadra
 *          (ad esempio ottenuto con trova_naufrago()) non è più valido.
 *
 * @see inizializza_squadra(), aggiungi_naufrago()
*/
void libera_squadra(Squadra *s);

/**
 * @brief Aggiunge un nuovo naufrago in fondo alla squadra.
 *
 * Crea un nodo @c Naufrago con la salute indicata e lo inserisce in coda
 * alla lista. Il naufrago riceve come identificativo il valore di
 * @c prossimo_naufrago, che viene poi incrementato; anche
 * @c numero_naufraghi aumenta di 1.
 *
 * @param[in, out] s Squadra a cui aggiungere il naufrago.
 * @param[in] salute Salute da assegnare al naufrago.
 * @retval true Naufrago aggiunto correttamente
 * @retval false @p s è @c NULL, @p salute è fuori intervallo, i contatori
 *               della squadra non sono validi o sono esauriti, oppure
 *               l'allocazione di memoria è fallita. In questi casi la squadra non viene modificata.
 *
 * @pre @p s deve essere stata inizializzata con inizializza_squadra().
 *
 * @note La funzione non restituisce l'identificativo assegnato: dopo una chiamata riuscita
 *       si trova in @c s->coda->identificativo.
 *
 * @par Esempio
 * @code{.c}
 * Squadra s;
 * inizializza_squadra(&s);
 *
 * if (aggiungi_naufrago(&s, 10)) {
 *     int id = s.coda->identificativo; // ID appena assegnato
 *     printf("Aggiunto il naufrago %d\n", id);
 * } else {
 *     printf("Impossibile aggiungere il naufrago\n");
 * }
 *
 * libera_squadra(&s);
 * @endcode
 *
 * @see rimuovi_naufrago(), libera_squadra()
*/
bool aggiungi_naufrago(Squadra *s, int salute);

/**
 * @brief Rimuovi un naufrago specifico.
 *
 * Cerca il naufrago con l'identificativo specificato. Se lo trova,
 * rimuove il nodo dalla lista e libera la memoria associata.
 *
 * @param[in, out] s Squadra da cui rimuovere il naufrago.
 * @param[in] identificativo Identificativo del naufrago da rimuovere.
 * @retval true Il naufrago è stato trovato e rimosso.
 * @retval false @p s è @c NULL, la squadra è vuota oppure
 *               non esiste un naufrago con l'identificativo indicato.
 *
 * @pre @p s deve essere stata inizializzata con inizializza_squadra().
 *
 * @warning Dopo la rimozione, eventuali puntatori al naufrago rimosso
 *          non sono più validi.
 *
 * @par Esempio
 * @code{.c}
 * Squadra s;
 * inizializza_squadra(&s);
 *
 * if (aggiungi_naufrago(&s, 10)) {
 *     int id = s.coda->identificativo;
 *
 *     if (rimuovi_naufrago(&s, id)) {
 *         printf("Rimosso il naufrago %d\n", id);
 *     } else {
 *         printf("Impossibile rimuovere il naufrago\n");
 *     }
 * }
 *
 * libera_squadra(&s);
 * @endcode
 *
 * @see aggiungi_naufrago(), libera_squadra()
*/
bool rimuovi_naufrago(Squadra *s, int identificativo);

/**
 * @brief Cerca un naufrago nella squadra tramite identificativo.
 *
 * Scorre la lista della squadra e restituisce un puntatore al naufrago
 * con l'identificativo indicato, se presente.
 *
 * @param[in, out] s Squadra in cui effettuare la ricerca
 * @param[in] identificativo Identificativo del naufrago da cercare.
 * @return Puntatore al naufrago trovato, oppure @c NULL se @p s è @c NULL
 *         o non esiste un naufrago con l'identificativo indicato.
 *
 * @pre Se @p s non è @c NULL, deve essere stata inizializzata con
 *      inizializza_squadra().
 *
 * @warning Il puntatore restituito non è più valido se il naufrago viene
 *          rimosso o se la squadra viene svuotata con libera_squadra().
 *
 * @par Esempio
 * @code{.c}
 * Squadra s;
 * inizializza_squadra(&s);
 *
 * if (aggiungi_naufrago(&s, 10)) {
 *     int id = s.coda->identificativo;
 *     Naufrago *n = trova_naufrago(&s, id);
 *
 *     if (n != NULL) {
 *         printf("Il naufrago %d ha salute %d\n",
 *                n->identificativo, n->salute);
 *     }
 * }
 *
 * libera_squadra(&s);
 * @endcode
 *
 * @see aggiungi_naufrago(), rimuovi_naufrago(), libera_squadra()
*/
Naufrago *trova_naufrago(Squadra *s, int identificativo);

/**
 * @brief Gestisce il consumo giornaliero dell'intera squadra.
 *
 * Per ogni naufrago, tenta di consumare una unità di cibo e una di acqua.
 * Se una risorsa non è disponibile, la salute del naufrago diminuisce;
 * i naufraghi che arrivano a salute zero vengono rimossi dalla squadra.
 * Al termine, la rete da pesca aggiunge una unità di cibo e la cisterna
 * una unità di acqua, se gli attrezzi corrispondenti sono attivi.
 *
 * @param[in, out] p Magazzino da cui consumare e a cui aggiungere risorse.
 * @param[in, out] s Squadra i cui naufraghi consumano le risorse.
 * @param[in] a Attrezzi che determinano l'eventuale produzione di cibo e acqua.
 * @retval true La gestione del consumo e della produzione è completata.
 * @retval false Un puntatore è @c NULL oppure non è possibile completare
 *               una delle operazioni. In caso di errore, alcune modifiche
 *               potrebbero essere già state applicate.
 *
 * @pre @p s deve essere stata inizializzata con inizializza_squadra().
 * @pre @p p e @p a devono essere inizializzati con le rispettive funzioni
 *      di inizializzazione.
 *
 * @par Esempio
 * @code{.c}
 * Squadra s;
 * Magazzino p;
 * Attrezzi a;
 *
 * inizializza_squadra(&s);
 * inizializza_magazzino(&p);
 * inizializza_attrezzi(&a);
 * aggiungi_naufrago(&s, 10);
 *
 * if (gestisci_consumo_squadra(&p, &s, &a)) {
 *     printf("Consumo giornaliero gestito\n");
 * } else {
 *     printf("Impossibile gestire il consumo giornaliero\n");
 * }
 *
 * libera_squadra(&s);
 * @endcode
 *
 * @see rimuovi_naufrago()
*/
bool gestisci_consumo_squadra(Magazzino *p, Squadra *s, Attrezzi *a);

/**
 * @brief Recupera la salute dei naufraghi della squadra.
 *
 * Aumenta di 3 punti la salute di ogni naufrago, senza superare il
 * valore massimo di 10.
 *
 * @param[in, out] s Squadra di cui recuperare la salute dei naufraghi.
 * @retval true Il recupero è stato completato, anche se la squadra è vuota.
 * @retval false @p s è @c NULL oppure non è stato possibile recuperare
 *               la salute di un naufrago.
 *
 * @pre @p s deve essere stata inizializzata con inizializza_squadra().
 *
 * @par Esempio
 * @code{.c}
 * Squadra s;
 * inizializza_squadra(&s);
 *
 * if (aggiungi_naufrago(&s, 5)) {
 *     int id = s.coda->identificativo;
 *
 *     if (gestisci_riposo_squadra(&s)) {
 *         Naufrago *n = trova_naufrago(&s, id);
 *         printf("Salute dopo il riposo: %d\n", n->salute);
 *     }
 * }
 *
 * libera_squadra(&s);
 * @endcode
 *
 * @see trova_naufrago()
*/
bool gestisci_riposo_squadra(Squadra *s);

/**
 * @brief Crea la lista dei naufraghi idonei a una spedizione.
 *
 * Inserisce nella lista di output un candidato per ogni naufrago con
 * salute maggiore o uguale a 3. I nodi @c Candidato vengono allocati
 * dinamicamente e puntano ai naufraghi originali; i naufraghi non vengono
 * copiati nè modificati.
 *
 * @param[in] s Squadra da cui selezionare i candidati.
 * @param[out] lista Indirizzo del puntatore alla lista risultante.
 * @retval true La lista è stata creata correttamente. Può essere vuota
 *              se nessun naufrago è idoneo.
 * @retval false @p s o @p lista è @c NULL, oppure un'allocazione di memoria
 *               è fallita. In caso di errore di allocazione, i nodi
 *               @c Candidato già creati vengono liberati.
 *
 * @pre @p s deve essere stata inizializzata con inizializza_squadra().
 *
 * @warning Il chiamante deve liberare i nodi @c Candidato della lista
 *          risultante. Non deve liberare i puntatori @c naufrago, che
 *          appartengono alla squadra.
 *
 * @par Esempio
 * @code{.c}
 * Squadra s;
 * Candidato *candidati = NULL;
 * inizializza_squadra(&s);
 *
 * aggiungi_naufrago(&s, 5);
 *
 * if (lista_naufraghi_spedizione_esito(&s, &candidati)) {
 *     for (Candidato *c = candidati; c != NULL; c = c->next) {
 *         printf("Candidato: ID %d, salute %d\n",
 *                c->naufrago->identificativo,
 *                c->naufrago->salute);
 *     }
 * }
 *
 * while (candidati != NULL) {
 *     Candidato *successivo = candidati->next;
 *     free(candidati);
 *     candidati = successivo;
 * }
 *
 * libera_squadra(&s);
 * @endcode
 *
 * @see lista_naufraghi_spedizione(), libera_squadra()
*/
bool lista_naufraghi_spedizione_esito(Squadra *s, Candidato **lista);

/**
 * @brief Restituisce la lista dei naufraghi idonei a una spedizione.
 *
 * Crea una lista di nodi @c Candidato per i naufraghi con salute
 * maggiore o uguale a 3. I nodi puntano ai naufraghi originali e non
 * ne viene creata una copia. La squadra non viene modificata.
 *
 * @param[in] s Squadra da cui selezionare i candidati.
 * @return Puntatore alla lista dei candidati, oppure @c NULL se non ci
 *         sono naufraghi idonei o se si verifica un errore.
 *
 * @pre @p s deve essere stata inizializzata con inizializza_squadra().
 *
 * @warning Il chiamante deve liberare i nodi @c Candidato restituiti,
 *          senza liberare i naufraghi a cui puntano.
 *
 * @see lista_naufraghi_spedizione_esito()
 */
Candidato *lista_naufraghi_spedizione(Squadra *s);

/**
 * @brief Mostra a schermo i naufraghi della squadra.
 *
 * Stampa l'identificativo e la salute di ogni naufrago. Se la squadra
 * è vuota, stampa un messaggio che lo segnala.
 *
 * @param[in] s Squadra di cui mostrare i naufraghi.
 * @retval true Le informazioni della squadra sono state mostrate.
 * @retval false @p s è @c NULL.
 *
 * @pre @p s deve essere stata inizializzata con inizializza_squadra().
 *
 * @par Esempio
 * @code{.c}
 * Squadra s;
 * inizializza_squadra(&s);
 * aggiungi_naufrago(&s, 8);
 *
 * if (!mostraNaufraghi_user(&s)) {
 *     printf("Impossibile mostrare la squadra\n");
 * }
 *
 * libera_squadra(&s);
 * @endcode
 *
 * @see inizializza_squadra(), aggiungi_naufrago()
*/
bool mostraNaufraghi_user(const Squadra *s);

#endif //NAUFRAGHI_C_NAUFRAGHI_H