# Eventi dei terreni

`eventi_terreni.c/.h` contiene gli eventi importati e adattati dal branch `nicola` (commit `7218471`). Il modulo usa direttamente `Partita`, `Naufrago`, le API del magazzino e la lista della squadra condivisi dal branch `stefano`; non duplicare `tipi.h`, la gestione della squadra o le funzioni del magazzino.

Il generatore condiviso `../comune/dado.c/.h` proviene dal branch `nicola` ed è usato anche da raccolta, cure e missione del faro. Quando si aggiornano gli eventi dal branch `nicola`, confrontare principalmente questi file e mantenere le firme adattate in `eventi_terreni.h`.

Il checkout ora contiene il generatore della mappa di Lorenzo in `../mappa/`. Il gestore del movimento e delle spedizioni non è presente, quindi gli eventi non vengono ancora invocati durante una partita.
