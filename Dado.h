/**
 * @file dado.h
 * @brief Libreria per la simulazione del lancio e della stampa di un dado.
 */

#ifndef DADO_H
#define DADO_H


/**
 * @brief Inizializza il generatore di numeri pseudocasuali.
 *
 * Imposta il seed utilizzando l'orario corrente di sistema tramite `time(NULL)`.
 * Deve essere invocata una sola volta all'avvio del programma (es. nel `main`).
 */
void inizializzaDado(void);

/**
 * @brief Stampa a video una sequenza di asterischi.
 *
 * @param n Numero di caratteri `'*'` da stampare prima del ritorno a capo.
 */
void stampaDado(int n);

/**
 * @brief Simula il lancio di un dado generando un valore casuale.
 *
 * Estrae un intero pseudocasuale nell'intervallo `[0, max]`,
 * ne stampa la rappresentazione tramite ::stampaDado e restituisce il valore.
 *
 * @param max Limite superiore incluso dell'estrazione (deve essere > 0).
 * @return int Il valore casuale estratto compreso tra `1` e `max`.
 */
int tiraDado(int max);

#endif /* DADO_H */