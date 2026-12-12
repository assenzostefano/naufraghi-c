#include "eventi_terreni.h"

#include "../comune/dado.h"
#include "../naufraghi/naufraghi.h"
#include "../partita/giornata.h"
#include "../risorse/risorse.h"

#include <limits.h>
#include <stdio.h>

/* Eventi adattati da EventiTerreni.c del branch nicola alle strutture Partita
   e alle API di risorse e squadra usate dal branch stefano. */
typedef struct Animale {
    const char *nome;
    int soglia_colpo_fatale;
    int danno;
    int cibo;
} Animale;

static bool esploratore_valido(Partita *p, Naufrago *n) {
    return p != NULL && n != NULL
        && trova_naufrago(&p->squadra, n->identificativo) == n;
}

static EsitoEvento applica_danno(Partita *p, Naufrago *n, int danno) {
    if (!esploratore_valido(p, n) || danno < 0) return EVENTO_ERRORE;

    n->salute -= danno;
    if (n->salute > 0) return EVENTO_CONTINUA;

    n->salute = 0;
    printf("Il naufrago %d è morto durante la spedizione.\n", n->identificativo);
    if (!rimuovi_naufrago(&p->squadra, n->identificativo)) return EVENTO_ERRORE;
    return EVENTO_NAUFRAGO_MORTO;
}

static EsitoEvento combatti(Partita *p, Naufrago *n, const Animale *animale) {
    if (!esploratore_valido(p, n) || animale == NULL) return EVENTO_ERRORE;

    printf("Il naufrago %d incontra %s.\n", n->identificativo, animale->nome);
    while (n->salute > 0) {
        int tiro = tiraDado(6);
        printf("Tiro d'attacco: %d. ", tiro);
        if (tiro > animale->soglia_colpo_fatale) {
            printf("%s sconfitto.\n", animale->nome);
            if (animale->cibo > 0
                && !aggiungi_cibo(&p->magazzino, animale->cibo)) {
                printf("Bottino non aggiunto: capacità del magazzino esaurita.\n");
            }
            return EVENTO_CONTINUA;
        }

        printf("Attacco insufficiente; %s infligge %d danni.\n",
            animale->nome, animale->danno);
        EsitoEvento esito = applica_danno(p, n, animale->danno);
        if (esito != EVENTO_CONTINUA) return esito;
    }
    return EVENTO_NAUFRAGO_MORTO;
}

static bool aggiungi_risorse_spiaggia(Partita *p, int corda, int cibo) {
    if (p == NULL || p->magazzino.corda < 0 || p->magazzino.cibo < 0
        || p->magazzino.corda > INT_MAX - corda
        || p->magazzino.cibo > INT_MAX - cibo) return false;
    p->magazzino.corda += corda;
    p->magazzino.cibo += cibo;
    return true;
}

EsitoEvento attivaEventoForesta(Partita *p, Naufrago *n) {
    if (!esploratore_valido(p, n)) return EVENTO_ERRORE;

    switch (tiraDado(6)) {
        case 1:
            if (!aggiungi_cibo(&p->magazzino, 2))
                printf("Capacità del magazzino esaurita: cibo non aggiunto.\n");
            else printf("Albero da frutto: +2 cibo.\n");
            break;
        case 2:
            if (!aggiungi_legna(&p->magazzino, 3))
                printf("Capacità del magazzino esaurita: legna non aggiunta.\n");
            else printf("Tronchi caduti: +3 legna.\n");
            break;
        case 3:
            if (tiraDado(2) == 1) {
                printf("Le scimmie scappano senza rubare cibo.\n");
            } else {
                if (p->magazzino.cibo > 2) p->magazzino.cibo -= 2;
                else p->magazzino.cibo = 0;
                printf("Le scimmie rubano fino a 2 cibo.\n");
            }
            break;
        case 4: {
            const Animale cinghiale = {"cinghiale", 3, 2, 4};
            return combatti(p, n, &cinghiale);
        }
        case 5: {
            const Animale serpente = {"serpente", 3, 3, 0};
            return combatti(p, n, &serpente);
        }
        case 6: {
            EsitoEvento esito = applica_danno(p, n, 2);
            if (esito != EVENTO_CONTINUA) return esito;
            if (!aggiungi_legna(&p->magazzino, 1))
                printf("Capacità del magazzino esaurita: legna non aggiunta.\n");
            else printf("Rovi spinosi: −2 salute, +1 legna.\n");
            break;
        }
        default:
            return EVENTO_ERRORE;
    }
    return EVENTO_CONTINUA;
}

EsitoEvento attivaEventoSpiaggia(Partita *p, Naufrago *n) {
    if (!esploratore_valido(p, n)) return EVENTO_ERRORE;

    switch (tiraDado(6)) {
        case 1:
            printf("Conchiglie e sabbia: nessuna risorsa.\n");
            break;
        case 2:
            if (!aggiungi_cibo(&p->magazzino, 2))
                printf("Capacità del magazzino esaurita: cibo non aggiunto.\n");
            else printf("Granchi: +2 cibo.\n");
            break;
        case 3:
            if (!aggiungi_legna(&p->magazzino, 2))
                printf("Capacità del magazzino esaurita: legna non aggiunta.\n");
            else printf("Legname spiaggiato: +2 legna.\n");
            break;
        case 4:
            if (!aggiungi_risorse_spiaggia(p, 1, 1))
                printf("Capacità del magazzino esaurita: bottino non aggiunto.\n");
            else printf("Barile galleggiante: +1 corda e +1 cibo.\n");
            break;
        case 5:
            printf("Scogli taglienti: ");
            return applica_danno(p, n, tiraDado(6));
        case 6:
            if (!aggiungi_naufrago(&p->squadra, 6))
                return EVENTO_ERRORE;
            printf("Un nuovo superstite si unisce alla squadra con 6 salute.\n");
            break;
        default:
            return EVENTO_ERRORE;
    }
    return EVENTO_CONTINUA;
}

EsitoEvento attivaEventoPalude(Partita *p, Naufrago *n) {
    if (!esploratore_valido(p, n)) return EVENTO_ERRORE;

    if (tiraDado(6) <= 2) {
        printf("Sanguisughe: −2 salute.\n");
        return applica_danno(p, n, 2);
    }
    if (!aggiungi_cibo(&p->magazzino, 1))
        printf("Capacità del magazzino esaurita: cibo non aggiunto.\n");
    else printf("Carcassa nella palude: +1 cibo.\n");
    return EVENTO_CONTINUA;
}

EsitoEvento attivaEventoSorgente(Partita *p) {
    if (p == NULL) return EVENTO_ERRORE;
    bool gia_scoperta = p->sorgente_scoperta;
    if (!scopri_sorgente(p)) {
        printf("Impossibile aggiungere l'acqua della sorgente al magazzino.\n");
        return EVENTO_ERRORE;
    }
    if (gia_scoperta) {
        printf("Sorgente già scoperta: nessun bonus iniziale aggiuntivo.\n");
    } else {
        printf("Sorgente scoperta: +4 acqua. Da ora la raccolta dà +2 acqua complessive.\n");
    }
    return EVENTO_CONTINUA;
}

EsitoEvento eventoRelittoNave(Partita *p, Naufrago *n) {
    if (!esploratore_valido(p, n)) return EVENTO_ERRORE;

    printf("Lo scafo instabile del relitto infligge 2 danni.\n");
    EsitoEvento esito = applica_danno(p, n, 2);
    if (esito != EVENTO_CONTINUA) return esito;

    if (p->magazzino.legna < 0 || p->magazzino.legna > INT_MAX - 3) {
        printf("Capacità del magazzino esaurita: il luogo resta incompleto.\n");
        return EVENTO_CONTINUA;
    }
    if (!aggiungi_olio_lampada(&p->oggetti_faro)) return EVENTO_ERRORE;
    p->magazzino.legna += 3;
    printf("Relitto esplorato: recuperati olio per la lampada e +3 legna.\n");
    return EVENTO_CONTINUA;
}

static bool tribonacci_contiene(int valore, int a, int b, int c) {
    if (valore == 0 || valore == 1) return true;
    int prossimo = a + b + c;
    if (prossimo == valore) return true;
    if (prossimo > valore) return false;
    return tribonacci_contiene(valore, b, c, prossimo);
}

static int leggi_risposta_si_no(void) {
    char risposta;
    for (;;) {
        int letto = scanf(" %c", &risposta);
        if (letto != 1) return -1;
        int carattere;
        while ((carattere = getchar()) != '\n' && carattere != EOF) {
        }
        if (risposta == 's' || risposta == 'S') return 1;
        if (risposta == 'n' || risposta == 'N') return 0;
        printf("Rispondi Sì oppure No: ");
    }
}

EsitoEvento eventoGrottaDiCorallo(Partita *p, Naufrago *n) {
    if (!esploratore_valido(p, n)) return EVENTO_ERRORE;

    int numero = tiraDado(500);
    printf("L'iscrizione mostra %d. Appartiene alla sequenza di Tribonacci? [S/N]: ", numero);
    int risposta = leggi_risposta_si_no();
    if (risposta < 0) return EVENTO_ERRORE;

    bool appartiene = tribonacci_contiene(numero, 0, 0, 1);
    if ((risposta == 1) == appartiene) {
        if (!aggiungi_lente_faro(&p->oggetti_faro)) return EVENTO_ERRORE;
        printf("Risposta corretta: recuperata la lente del faro.\n");
        return EVENTO_CONTINUA;
    }

    printf("Risposta errata: la grotta crolla parzialmente e infligge 3 danni.\n");
    return applica_danno(p, n, 3);
}

