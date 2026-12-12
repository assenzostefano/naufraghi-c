# Naufraghi

Gioco survival a turni da terminale, scritto in C. Include le azioni dell'accampamento e la generazione procedurale della mappa 9×9.

## Compilazione e avvio

Con GCC su Linux, macOS o Windows (MinGW), dalla cartella principale del progetto:

```sh
gcc -std=c99 -Wall -Wextra -pedantic -O2 main.c src/comune/dado.c src/comune/input.c src/eventi/eventi_terreni.c src/eventi/faro.c src/mappa/mappa.c src/mappa/controllo_spedizione_temp.c src/naufraghi/naufraghi.c src/partita/giornata.c src/partita/partita.c src/risorse/risorse.c -o naufraghi
./naufraghi
```

Su Windows, avviare `naufraghi.exe` dopo la compilazione.

## Regole implementate

- La partita parte al giorno 1 con quattro naufraghi a salute 10 e 8 cibo, 8 acqua, zero legna, zero corde e zero infusi.
- Raccolta, riposo e spedizione completata occupano la giornata. Magazzino e laboratorio non fanno avanzare il giorno.
- Il controller temporaneo propone 1 nord, 2 sud, 3 ovest, 4 est e 5 rientro; una spedizione dura al massimo 8 passi.
- In raccolta ogni naufrago con almeno 3 salute tira un dado; gli esiti seguono la Tabella 1. La sorgente dà 4 acqua alla prima scoperta e aggiunge 2 acqua complessive a ogni successiva azione di raccolta.
- Alla sera ogni naufrago consuma 1 cibo e 1 acqua. Ogni risorsa mancante toglie 2 salute; chi arriva a zero viene rimosso. Rete e cisterna producono poi 1 cibo e 1 acqua rispettivamente.
- Il giorno 30 è giocabile; senza vittoria, la partita termina alla sua fase serale.
- Per il faro servono i tre oggetti e 10 legna. La combinazione ha quattro cifre da 1 a 9 e sono disponibili otto tentativi. Un fallimento consuma 10 legna; la combinazione resta la stessa per i tentativi successivi.

## Limiti attuali

Il branch Lorenzo fornisce la generazione della mappa, ma non il movimento. Per provare gli eventi senza attendere il controller WASD, `src/mappa/controllo_spedizione_temp.c/.h` aggiunge una navigazione numerica provvisoria. Questi due file e il collegamento in `giornata.c` vanno rimossi quando arriva il controller WASD.

I file di Lorenzo sono in `src/mappa/mappa.c/.h`; `genera_mappa()` viene chiamata all'avvio e salva la griglia nella partita. Il controller temporaneo mostra la griglia ed esegue gli eventi importati da Nicola in `src/eventi/eventi_terreni.c`. La tana del giaguaro resta senza evento, quindi la vittoria al faro non è raggiungibile. La generazione condivisa dei dadi è in `src/comune/dado.c/.h`.
