/**
 * @file Naufrago.h
 * @brief Libreria della definizione di un Naufrago e delle relative funzioni di gestione.
 */

#ifndef NAUFRAGO_H
#define NAUFRAGO_H
#include <stdio.h>
#include  <stdbool.h>
#include <stdlib.h>
#include "dado.h"
#include "Animali.h"
/**
 * @struct Naufrago
 * @brief Rappresenta un singolo naufrago con identificativo e punti vita.
 */
typedef struct Naufrago
{
    int id;   /**< Identificativo univoco del naufrago. */
    int vita; /**< Punti vita attuali del naufrago (valore massimo: 10). */
} Naufrago;

/**
 * @brief Alloca e inizializza un nuovo naufrago nello heap.
 *
 * @param[in] id Identificativo univoco da assegnare al naufrago.
 * @return Puntatore al nuovo Naufrago allocato, oppure NULL in caso di errore di allocazione.
 */
Naufrago* creaNaufrago(int id);

/**
 * @brief Aggiunge x punti vita al naufrago n (senza superare il massimo consentito).
 *
 * @param[in,out] n Puntatore al naufrago da curare.
 * @param[in] x Quantità di punti vita da aggiungere.
 */
void aggiungiVita(Naufrago *n, int x);

/**
 * @brief Sottrae x punti vita al naufrago n.
 * accetta solo numeri positivi, e la somma con la vita attuale deve essere <= 10.
 * @param[in,out] n Puntatore al naufrago che subisce la perdita di vita.
 * @param[in] x Quantità di punti vita da sottrarre.
 */
void togliVita(Naufrago *n, int x);

/**
 * @brief Gestisce un combattimento per il naufrago n dato un valore di colpo fatale.
 * Restituisce i danni inflitti dal nemico nel caso di fallimento.
 * @param[in,out] n Puntatore al naufrago coinvolto nel combattimento.
 * @param[in] colpoFatale Soglia del colpo fatale durante lo scontro, se il dado genera un numero > colpoFatale allora il nemico è battuto
 */
bool combatti(Naufrago *n, Animale nemico);

/**
 * @brief Libera la memoria allocata per il naufrago n.
 *
 * @param[in,out] n Puntatore al naufrago da deallocare.
 */
void freeNaufrago(Naufrago *n);

#endif // NAUFRAGO_H