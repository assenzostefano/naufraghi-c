# Naufraghi

Gioco survival a turni da terminale, scritto in C. Include le azioni dell'accampamento e la generazione procedurale della mappa 9×9.

## Compilazione e avvio

Con GCC su Linux, macOS o Windows (MinGW), dalla cartella principale del progetto:

```sh
gcc -std=c99 -Wall -Wextra -pedantic -O2 main.c src/comune/dado.c src/comune/input.c src/eventi/eventi_terreni.c src/eventi/faro.c src/mappa/mappa.c src/mappa/controllo_spedizione.c src/naufraghi/naufraghi.c src/partita/giornata.c src/partita/partita.c src/risorse/risorse.c -o naufraghi
./naufraghi
```

Su Windows, avviare `naufraghi.exe` dopo la compilazione.

## Regole implementate

- La partita parte al giorno 1 con quattro naufraghi a salute 10 e 8 cibo, 8 acqua, zero legna, zero corde e zero infusi.
- Raccolta, riposo e spedizione completata occupano la giornata. Magazzino e laboratorio non fanno avanzare il giorno.
- Durante la spedizione usa W/A/S/D per muoverti e R per rientrare; una spedizione dura al massimo 8 passi.
- In raccolta ogni naufrago con almeno 3 salute tira un dado; gli esiti seguono la Tabella 1. La sorgente dà 4 acqua alla prima scoperta e aggiunge 2 acqua complessive a ogni successiva azione di raccolta.
- Alla sera ogni naufrago consuma 1 cibo e 1 acqua. Ogni risorsa mancante toglie 2 salute; chi arriva a zero viene rimosso. Rete e cisterna producono poi 1 cibo e 1 acqua rispettivamente.
- Il giorno 30 è giocabile; senza vittoria, la partita termina alla sua fase serale.
- Per il faro servono i tre oggetti e 10 legna. La combinazione ha quattro cifre da 1 a 9 e sono disponibili otto tentativi. Un fallimento consuma 10 legna; la combinazione resta la stessa per i tentativi successivi.

## Limiti attuali

Il modulo `src/mappa/mappa.c/.h` mantiene la generazione e la visualizzazione della mappa di Lorenzo. Il controller WASD di Lorenzo è stato adattato in `src/mappa/controllo_spedizione.c/.h` per ricevere partita e naufrago, applicare gli eventi e terminare la spedizione al rientro, alla morte o al raggiungimento del limite di passi.

`genera_mappa()` viene chiamata all'avvio e salva la griglia nella partita. Gli eventi adattati dal branch Nicola sono in `src/eventi/eventi_terreni.c`; la tana del giaguaro resta senza evento, quindi la chiave manca e la vittoria al faro non è ancora raggiungibile. La generazione condivisa dei dadi è in `src/comune/dado.c/.h`.
