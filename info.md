Task della mia parte:

Nicola Pellizzari:

- Tabelle degli eventi di Spiaggia e Foresta FATTO 
- Funzione di combattimento generica (Colpo Fatale, danno, ritiro del dado), da riusare per cinghiale, serpente e giaguaro FATTO
- Trappole e effetti di Palude, Sorgente FATTO 
- Relitto, Tana del Giaguaro,Grotta di Corallo con Tribonacci ricorsivo FATTO QUASI
note combattimento:
nel combattimento si hanno 3 possibilità, combattimento con serpente,cinghiale e giaguaro.
il metodo del naufrago combatti esegue un solo attacco:
viene tirato il dado, se maggiore del cf allora vince e quindi restituira danni  = 0 e il main gestirà le ricompense in base a quale animale ha attaccato, se esce un numero > 0 allora il metodo del combattimento nel main rimuoverà vita dal naufrago 

Main 
-combattimento()