/**
 * @file Animali.h
 * @brief Definizione della struttura Animale .
 */

#ifndef ANIMALI_H
#define ANIMALI_H

#define NUM_ANIMALI 3

/**
 * @struct Animale
 * @brief Rappresenta un animale selvatico con le relative statistiche di combattimento e ricompensa.
 */
typedef struct Animale {
    const char *nome;  /**< Nome dell'animale. */
    int danno;         /**< Punti vita sottratti al naufrago se non sconfigge l'animale. */
    int cf;   /**< Valore minimo del dado per uccidere l'animale. */
    int cibo;          /**< Quantità di cibo ottenuta se l'animale viene sconfitto. */
} Animale;


#endif // ANIMALI_H