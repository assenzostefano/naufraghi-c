/**
 * @file EventiTerreni.h
 * @brief Interfaccia per la gestione degli eventi casuali dei vari terreni (Foresta e Spiaggia).
 */
#ifndef EVENTITERRENI_H
#define EVENTITERRENI_H

#include <stdio.h>
#include "Naufrago.h"
#include "magazzino.h"

/**
 * @brief Funzione di avvio dell'evento foresta.
 * La funzione all'inizio tira il dado (1-6); a seconda del risultato usciranno questi possibili 6 eventi:
 * - 1: Albero da frutto (+2 Cibo all'accampamento)
 * - 2: Tronchi caduti (+3 Legna all'accampamento)
 * - 3: Scimmie ladre (-2 Cibo dall'accampamento)
 * - 4: Incontro con un Cinghiale (combattimento)
 * - 5: Incontro con un Serpente (combattimento)
 * - 6: Trappola (-2 punti vita al naufrago)
 * 
 * @param n Puntatore al naufrago attivo.
 * @param m Puntatore al magazzino dell'accampamento.
 */
void attivaEventoForesta(Naufrago *n, Magazzino *m);

/**
 * @brief Funzione di avvio dell'evento spiaggia.
 * La funzione all'inizio tira il dado (1-6); a seconda del risultato usciranno questi possibili 6 eventi:
 * - 1: Conchiglie e sabbia (nessun effetto)
 * - 2: Granchi (+2 Cibo all'accampamento)
 * - 3: Legname spiaggiato (+2 Legna all'accampamento)
 * - 4: Barile galleggiante (+1 Corda e +1 Cibo all'accampamento)
 * - 5: Scogli taglienti (trappola: perde da 1 a 6 punti vita in base a un secondo tiro di dado)
 * - 6: Un altro superstite! (aggiunge un nuovo naufrago alla squadra con 6 punti salute)
 * 
 * @param n Puntatore al naufrago attivo.
 * @param m Puntatore al magazzino dell'accampamento.
 */
void attivaEventoSpiaggia(Naufrago *n, Magazzino *m);


void EventoGrottaDiCorallo(Naufrago *n,Magazzino *m);
#endif // EVENTITERRENI_H