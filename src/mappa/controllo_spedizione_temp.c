/*
 * TEMPORANEO: controller da terminale con menu numerico.
 * Rimuovere questo file quando Lorenzo consegna il controller WASD.
 * mappa.c e mappa.h restano il codice originale del branch lorenzo.
 */
#include "controllo_spedizione_temp.h"

#include "../comune/input.h"
#include "../eventi/eventi_terreni.h"
#include "../eventi/faro.h"
#include "../naufraghi/naufraghi.h"

#include <stdio.h>

typedef enum EsitoControlloTemp {
    CONTROLLO_TEMP_CONTINUA,
    CONTROLLO_TEMP_TERMINA,
    CONTROLLO_TEMP_NAUFRAGO_MORTO
} EsitoControlloTemp;

static bool dentro_mappa(int riga, int colonna) {
    return riga >= 0 && riga < DIM_MAPPA && colonna >= 0 && colonna < DIM_MAPPA;
}

static char simbolo_terreno(TipoTerreno tipo, bool visitata) {
    switch (tipo) {
        case ACCAMPAMENTO: return '@';
        case SPIAGGIA: return visitata ? 'B' : 'b';
        case FORESTA: return visitata ? 'F' : 'f';
        case PALUDE: return visitata ? 'P' : 'p';
        case COLLINA: return visitata ? 'C' : 'c';
        case SORGENTE: return visitata ? 'O' : 'o';
        case SENTIERO: return visitata ? '=' : '-';
        case RELITTO: return visitata ? 'R' : 'r';
        case GROTTA: return visitata ? 'G' : 'g';
        case TANA: return visitata ? 'T' : 't';
        case FARO: return visitata ? 'L' : 'l';
        default: return '?';
    }
}

static void stampa_mappa_temp(const Partita *p, int riga, int colonna,
    int passi, const Naufrago *n) {
    printf("Mappa dell'isola - Giorno %d | %d passi",
        p->giorno, passi);
    if (n != NULL) printf(" | Naufrago %d (%d vita)", n->identificativo, n->salute);
    printf("\n   ");
    for (int c = 0; c < DIM_MAPPA; c++) printf("%d ", c);
    printf("\n");

    for (int r = 0; r < DIM_MAPPA; r++) {
        printf("%d  ", r);
        for (int c = 0; c < DIM_MAPPA; c++) {
            char simbolo;
            if (n != NULL && r == riga && c == colonna
                && !(r == RIGA_ACCAMPAMENTO && c == COL_ACCAMPAMENTO)) {
                simbolo = '#';
            } else if (p->mappa[r][c].stato == CASELLA_NASCOSTA) {
                simbolo = '?';
            } else {
                simbolo = simbolo_terreno(p->mappa[r][c].tipo,
                    p->mappa[r][c].stato == CASELLA_VISITATA);
            }
            printf("%c ", simbolo);
        }
        printf("\n");
    }
    printf("Legenda: # naufrago  @ accampamento  b/B spiaggia  f/F foresta\n"
        "         p/P palude  c/C collina  o/O sorgente  -/= sentiero\n"
        "         r/R relitto  g/G grotta  t/T tana  l/L faro  ? nascosta\n");
}

static void rivela_collina_temp(Partita *p, int riga, int colonna) {
    for (int dr = -1; dr <= 1; dr++) {
        for (int dc = -1; dc <= 1; dc++) {
            int r = riga + dr, c = colonna + dc;
            if (dentro_mappa(r, c) && p->mappa[r][c].stato == CASELLA_NASCOSTA)
                p->mappa[r][c].stato = CASELLA_RIVELATA;
        }
    }
}

static void rivela_sentieri_temp(Partita *p, int riga, int colonna) {
    static const int dr[] = {-1, 1, 0, 0};
    static const int dc[] = {0, 0, -1, 1};
    bool cambiata;
    p->mappa[riga][colonna].stato = CASELLA_VISITATA;

    do {
        cambiata = false;
        for (int r = 0; r < DIM_MAPPA; r++) {
            for (int c = 0; c < DIM_MAPPA; c++) {
                if (p->mappa[r][c].tipo != SENTIERO
                    || p->mappa[r][c].stato == CASELLA_NASCOSTA) continue;
                for (int i = 0; i < 4; i++) {
                    int nr = r + dr[i], nc = c + dc[i];
                    if (dentro_mappa(nr, nc)
                        && p->mappa[nr][nc].tipo == SENTIERO
                        && p->mappa[nr][nc].stato == CASELLA_NASCOSTA) {
                        p->mappa[nr][nc].stato = CASELLA_RIVELATA;
                        cambiata = true;
                    }
                }
            }
        }
    } while (cambiata);
}

static bool luogo_speciale_incompleto(const Partita *p, TipoTerreno tipo) {
    if (tipo == RELITTO) return !p->oggetti_faro.olio_lampada;
    if (tipo == GROTTA) return !p->oggetti_faro.lente_faro;
    return false;
}

static EsitoEvento risolvi_casella_temp(Partita *p, Naufrago *n,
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
            rivela_collina_temp(p, riga, colonna);
            printf("Dalla collina si rivelano le caselle adiacenti.\n");
            return EVENTO_CONTINUA;
        case SENTIERO:
            rivela_sentieri_temp(p, riga, colonna);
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

bool esegui_spedizione_temp(Partita *p, Naufrago *n) {
    if (p == NULL || n == NULL || n->salute < 3
        || trova_naufrago(&p->squadra, n->identificativo) != n) return false;

    int riga = RIGA_ACCAMPAMENTO;
    int colonna = COL_ACCAMPAMENTO;
    int passi = 0;
    bool spedizione_finita = false;

    while (passi < MAX_PASSI_SPEDIZIONE && !spedizione_finita) {
        stampa_mappa_temp(p, riga, colonna, passi, n);
        printf("Direzione: 1 nord, 2 sud, 3 ovest, 4 est, 5 rientra al campo: ");
        int scelta = leggi_intero();
        if (scelta == 5 || scelta == -1) break;

        int nuova_riga = riga, nuova_colonna = colonna;
        switch (scelta) {
            case 1: nuova_riga--; break;
            case 2: nuova_riga++; break;
            case 3: nuova_colonna--; break;
            case 4: nuova_colonna++; break;
            default:
                printf("Scelta non valida; inserisci un numero da 1 a 5.\n");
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

        EsitoEvento esito = risolvi_casella_temp(p, n, riga, colonna,
            &spedizione_finita);
        if (esito == EVENTO_NAUFRAGO_MORTO) break;
        if (esito == EVENTO_ERRORE)
            printf("Evento non completato; la spedizione continua.\n");
        if (p->stato_partita == PARTITA_VINTA) spedizione_finita = true;
    }

    printf("Ritorno all'accampamento.\n");
    return true;
}
