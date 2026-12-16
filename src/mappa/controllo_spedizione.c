#include "controllo_spedizione.h"

#include "../eventi/eventi_terreni.h"
#include "../eventi/faro.h"
#include "../naufraghi/naufraghi.h"

#include <stdio.h>

static bool dentro_mappa(int riga, int colonna) {
    return riga >= 0 && riga < DIM_MAPPA && colonna >= 0 && colonna < DIM_MAPPA;
}

static void stampa_mappa_spedizione(const Partita *p, int riga, int colonna,
    int passi, const Naufrago *n) {
    printf("Mappa dell'isola - Giorno %d | %d passi", p->giorno, passi);
    if (n != NULL) printf(" | Naufrago %d (%d vita)", n->identificativo, n->salute);
    printf("\n");
    stampa_mappa(p->mappa, riga, colonna, true);
}

static bool luogo_speciale_incompleto(const Partita *p, TipoTerreno tipo) {
    if (tipo == RELITTO) return !p->oggetti_faro.olio_lampada;
    if (tipo == GROTTA) return !p->oggetti_faro.lente_faro;
    return false;
}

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
