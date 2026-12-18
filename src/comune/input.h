/**
 * @file input.h
 * @brief Gestione input utente
*/

#ifndef NAUFRAGHI_C_INPUT_H
#define NAUFRAGHI_C_INPUT_H

/**
 * @brief Legge un intero dallo standard input.
 *
 * Legge un valore con @c scanf. Se l’input non è numerico, scarta i
 * caratteri rimanenti della riga e restituisce 0.
 *
 * @return Il valore letto, @c 0 se l’input non è numerico oppure @c -1
 *         se viene raggiunta la fine dell’input.
 *
 * @note Il valore restituito non distingue un input non numerico
 *       dall’inserimento valido di @c 0.
 *
 * @par Esempio
 * @code{.c}
 * int valore = leggi_intero();
 *
 * if (valore == -1) {
 *     printf("Input terminato\n");
 * } else if (valore < 1 || valore > 9) {
 *     printf("Inserisci un numero da 1 a 9\n");
 * } else {
 *     printf("Hai inserito %d\n", valore);
 * }
 * @endcode
*/
int leggi_intero(void);

#endif