#include "dado.h"
#include "Foresta.h"
#include "Spiaggia.h"
#include "Naufrago.h"
#include "magazzino.h"
#include "EventiTerreni.h"


#include <stdio.h>
#include  <stdbool.h>
#include <stdlib.h>


    
//logica di gioco





int main(void)
{ 
    Squadra *s = malloc(sizeof(Squadra));
    inizializza_squadra(s);
    //4 naufraghi con 10 di vita 
    aggiungi_naufrago(s,10);
    aggiungi_naufrago(s,10);
    aggiungi_naufrago(s,10);
    aggiungi_naufrago(s,10);
    
    inizializzaDado();    //setup del dado
    Magazzino *m = creaMagazzino(5,5,5,5);
    Naufrago* n = s->testa;
    
   
 
    EventoGrottaDiCorallo(n,m);
    

    return 0;
}
