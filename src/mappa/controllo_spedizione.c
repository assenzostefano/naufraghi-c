/**
 * @file controllo_spedizione.c
 * @brief Gestione controllo spedizioni
*/

#include "controllo_spedizione.h"

#include "../eventi/eventi_terreni.h"
#include "../eventi/faro.h"
#include "../naufraghi/naufraghi.h"

#include <stdio.h>

/**
 * @brief Verifica se una posizione rientra nei limiti della mappa.
 *
 * @param[in] riga Indice di riga da verificare.
 * @param[in] colonna Indice di colonna da verificare.
 * @retval true Entrambi gli indici sono compresi tra @c 0 e
 *              @c DIM_MAPPA - 1.
 * @retval false Almeno un indice è fuori dai limiti.
*/
static bool dentro_mappa(int riga, int colonna) {
    return riga >= 0 && riga < DIM_MAPPA && colonna >= 0 && colonna < DIM_MAPPA;
}

/**
 * @brief Mostra la mappa con le informazioni della spedizione.
 *
 * Stampa il giorno, il numero di passi e, se presente, i dati del naufrago.
 * Poi mostra la mappa evidenziando la posizione corrente.
 *
 * @param[in] p Partita da cui leggere il giorno e la mappa.
 * @param[in] riga Riga della posizione corrente.
 * @param[in] colonna Colonna della posizione corrente.
 * @param[in] passi Numero di passi compiuti nella spedizione.
 * @param[in] n Naufrago in spedizione, oppure @c NULL.
*/
static void stampa_mappa_spedizione(const Partita *p, int riga, int colonna,
    int passi, const Naufrago *n) {
    printf("Mappa dell'isola - Giorno %d | %d passi", p->giorno, passi);
    if (n != NULL) printf(" | Naufrago %d (%d vita)", n->identificativo, n->salute);
    printf("\n");
    stampa_mappa(p->mappa, riga, colonna, true);
}

/**
 * @brief Verifica se un luogo speciale richiede ancora un oggetto.
 *
 * Il relitto è incompleto se manca l'olio della lampada; la grotta è
 * incompleta se manca la lente del faro. Per gli altri terreni restituisce
 * @c false.
 *
 * @param[in] p Partita da cui leggere gli oggetti del faro.
 * @param[in] tipo Tipo di terreno da verificare.
 * @retval true Il luogo è un relitto o una grotta e manca il relativo oggetto.
 * @retval false Il luogo non è uno di questi, oppure l'oggetto è disponibile.
*/
static bool luogo_speciale_incompleto(const Partita *p, TipoTerreno tipo) {
    if (tipo == RELITTO) return !p->oggetti_faro.olio_lampada;
    if (tipo == GROTTA) return !p->oggetti_faro.lente_faro;
    return false;
}

/**
 * @brief Gestisce l'ingresso in una casella durante la spedizione.
 *
 * In base al terreno, aggiorna lo stato della casella e attiva l'evento
 * associato. Per il faro verifica i requisiti e, se possibile, avvia la
 * missione e segnala la fine della spedizione tramite
 * @p spedizione_finita. Restituisce l'esito dell'evento attivato.
 *
 * @param[in, out] p Partita in cui si svolge la spedizione.
 * @param[in, out] n Naufrago che esplora la casella.
 * @param[in] riga Riga della casella da gestire.
 * @param[in] colonna Colonna della casella da gestire.
 * @param[out] spedizione_finita Indirizzo del flag impostato a @c true
 *                                se la missione del faro termina la spedizione.
 * @return Esito dell'evento attivato, per esempio continuazione, morte del
 *         naufrago o errore.
*/
static EsitoEvento risolvi_casella(Partita *p, Naufrago *n,
    int riga, int colonna, bool *spedizione_finita) {
    Casella *casella = &p->mappa[riga][colonna];
    TipoTerreno tipo = casella->tipo;
    bool incompleta = luogo_speciale_incompleto(p, tipo);
    if (casella->stato == CASELLA_VISITATA && !incompleta && tipo != FARO)
        return EVENTO_CONTINUA;

    if (tipo == FARO) {
        if (!verifica_requisiti_faro(p)) {
            printf("Per tentare il faro servono i tre oggetti e almeno 10 legna.\n");
            casella->stato = CASELLA_RIVELATA;
            return EVENTO_CONTINUA;
        }
        (void)missione_faro(p);
        *spedizione_finita = true;
        return EVENTO_CONTINUA;
    }

    if (tipo != RELITTO && tipo != GROTTA)
        casella->stato = CASELLA_VISITATA;

    switch (tipo) {
        case SPIAGGIA: return attivaEventoSpiaggia(p, n);
        case FORESTA: return attivaEventoForesta(p, n);
        case PALUDE: return attivaEventoPalude(p, n);
        case SORGENTE: return attivaEventoSorgente(p);
        case COLLINA:
            rivela_collina(p->mappa, riga, colonna);
            printf("Dalla collina si rivelano le caselle adiacenti.\n");
            return EVENTO_CONTINUA;
        case SENTIERO:
            rivela_sentieri(p->mappa, riga, colonna);
            printf("Il sentiero rivela i sentieri collegati.\n");
            return EVENTO_CONTINUA;
        case RELITTO: {
            EsitoEvento esito = eventoRelittoNave(p, n);
            if (p->oggetti_faro.olio_lampada) casella->stato = CASELLA_VISITATA;
            else casella->stato = CASELLA_RIVELATA;
            return esito;
        }
        case GROTTA: {
            EsitoEvento esito = eventoGrottaDiCorallo(p, n);
            if (p->oggetti_faro.lente_faro) casella->stato = CASELLA_VISITATA;
            else casella->stato = CASELLA_RIVELATA;
            return esito;
        }
        case TANA:
            printf("La tana del giaguaro non ha ancora un evento collegato.\n");
            return EVENTO_CONTINUA;
        case ACCAMPAMENTO:
        case FARO:
        default:
            return EVENTO_CONTINUA;
    }
}

bool esegui_spedizione_partita(Partita *p, Naufrago *n) {
    if (p == NULL || n == NULL || n->salute < 3
        || trova_naufrago(&p->squadra, n->identificativo) != n) return false;

    int riga = RIGA_ACCAMPAMENTO;
    int colonna = COL_ACCAMPAMENTO;
    int passi = 0;
    bool spedizione_finita = false;

    while (passi < MAX_PASSI_SPEDIZIONE && !spedizione_finita) {
        stampa_mappa_spedizione(p, riga, colonna, passi, n);
        printf("Direzione (W/A/S/D) oppure R per rientrare al campo: ");
        char comando;
        if (scanf(" %c", &comando) != 1) break;
        if (comando == 'r' || comando == 'R') {
            printf("Ritorni all'accampamento.\n");
            break;
        }

        int nuova_riga = riga, nuova_colonna = colonna;
        switch (comando) {
            case 'w': case 'W': nuova_riga--; break;
            case 's': case 'S': nuova_riga++; break;
            case 'a': case 'A': nuova_colonna--; break;
            case 'd': case 'D': nuova_colonna++; break;
            default:
                printf("Comando non valido! Usa W, A, S, D oppure R.\n");
                continue;
        }
        if (!dentro_mappa(nuova_riga, nuova_colonna)) {
            printf("Non puoi oltrepassare il bordo dell'isola.\n");
            continue;
        }

        riga = nuova_riga;
        colonna = nuova_colonna;
        passi++;
        if (riga == RIGA_ACCAMPAMENTO && colonna == COL_ACCAMPAMENTO) {
            printf("Sei rientrato all'accampamento.\n");
            break;
        }
        if (p->mappa[riga][colonna].stato == CASELLA_NASCOSTA)
            p->mappa[riga][colonna].stato = CASELLA_RIVELATA;

        EsitoEvento esito = risolvi_casella(p, n, riga, colonna,
            &spedizione_finita);
        if (esito == EVENTO_NAUFRAGO_MORTO) break;
        if (esito == EVENTO_ERRORE)
            printf("Evento non completato; la spedizione continua.\n");
        if (p->stato_partita == PARTITA_VINTA) spedizione_finita = true;
    }

    if (passi == MAX_PASSI_SPEDIZIONE && !spedizione_finita)
        printf("Hai terminato gli %d passi: rientro automatico all'accampamento.\n",
            MAX_PASSI_SPEDIZIONE);
    stampa_mappa(p->mappa, RIGA_ACCAMPAMENTO, COL_ACCAMPAMENTO, false);
    return true;
}