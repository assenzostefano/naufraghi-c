#include "dado.h"
#include "Naufrago.h"
#include "Animali.h"
#include <stdio.h>
#include  <stdbool.h>
#include <stdlib.h>

//Danno dei nemici
#define danno_Serpente 3
#define danno_Giauguaro 4
#define danno_Cinghiale 2 
#define danno_Trappola 2
//Colpo fatale dei nemici
#define cf_Serpente 3
#define cf_Giaguaro 4
#define cf_Cignhiale 3
//risorse aquisite dai nemici c= cibo, l=legna, c= corda
//Serpente
#define cS 4
//Cinghiale
#define cC 4
//Giaguaro
#define cG 4
//MAIN TEST
     const Animale animali[] = {// array di animali,definizione in Animali.h
    {"Serpente",  danno_Serpente,  cf_Serpente,  cS},
    {"Cinghiale", danno_Cinghiale, cf_Cignhiale, cC},
    {"Giaguaro",  danno_Giauguaro,  cf_Giaguaro,  cG}};
    
//logica di gioco
void combattimento(int tipoAnimale,Naufrago *n){//va reiterato se il combattimento fallisce, finche il naufrago non muore
   
    printf("il combattimento contro %s è iniziato\n",animali[tipoAnimale].nome);

    if (combatti(n,animali[tipoAnimale]))
    {printf("il naufrago %d è rimasto con %d di vita\n",n->id,n->vita);   
    }
    else{  
        printf("il naufrago %d è morto in combattimento :( ci dispiace\n",n->id);
    }
    printf("\n");


}






int main(void)
{
    //setup del dado
    inizializzaDado();
   Naufrago* n = creaNaufrago(1);
   
    
   combattimento(2,n);
    printf("\n");

    return 0;
}
