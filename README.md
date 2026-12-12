# Naufraghi

Gioco survival a turni da terminale, scritto in C. Il progetto implementa la squadra, le risorse, la raccolta vicino al campo, il riposo, il laboratorio, la fase serale e la missione del faro.

## Compilazione e avvio

Con GCC su Linux, macOS o Windows (MinGW):

```sh
gcc -std=c11 -Wall -Wextra -pedantic main.c src/comune/input.c src/partita/giornata.c src/partita/partita.c src/naufraghi/naufraghi.c src/risorse/risorse.c src/eventi/faro.c -o naufraghi
./naufraghi
```

Su Windows, avviare `naufraghi.exe` dopo la compilazione.

## Regole implementate

- La partita parte al giorno 1 con quattro naufraghi a salute 10 e 8 cibo, 8 acqua, zero legna, zero corde e zero infusi.
- Raccolta, riposo e spedizione completata occupano la giornata. Magazzino e laboratorio non fanno avanzare il giorno.
- In raccolta ogni naufrago con almeno 3 salute tira un dado; gli esiti seguono la Tabella 1. La sorgente dà 4 acqua alla prima scoperta e aggiunge 2 acqua complessive a ogni successiva azione di raccolta.
- Alla sera ogni naufrago consuma 1 cibo e 1 acqua. Ogni risorsa mancante toglie 2 salute; chi arriva a zero viene rimosso. Rete e cisterna producono poi 1 cibo e 1 acqua rispettivamente.
- Il giorno 30 è giocabile; senza vittoria, la partita termina alla sua fase serale.
- Per il faro servono i tre oggetti e 10 legna. La combinazione ha quattro cifre da 1 a 9 e sono disponibili otto tentativi. Un fallimento consuma 10 legna; la combinazione resta la stessa per i tentativi successivi.

## Limiti attuali

Il modulo della mappa non è presente in questo checkout. Di conseguenza non sono ancora collegate l'esplorazione, il movimento, gli eventi dei terreni, la scoperta della sorgente tramite visita e l'avvio della missione del faro dalla relativa casella. `scopri_sorgente()` applica il bonus iniziale e va chiamata dal gestore della mappa alla prima visita della sorgente.
