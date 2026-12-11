/**
 * @file Naufrago.c
 * @brief Libreria dell'implementazione di Naufrago.
 */


#include "Naufrago.h"


Naufrago* creaNaufrago(int id){
    Naufrago *n = malloc(sizeof(Naufrago));
    n->id = id;
    n->vita = 10;
    return n;
}
void aggiungiVita(Naufrago *n, int x){
    //printf("aggiungi vita x = %d",x ):
    if ((n->vita + x) <= 10 && x > 0)
    {
        n->vita = n->vita + x;
    }
}



void togliVita(Naufrago *n, int x){
        //printf("togli vita x = %d",x ):
    if (x >= 0)
    {
        n->vita = n->vita - x;
    }
    if (n->vita <= 0)
    {
        n->vita = 0;
        //rimuovi_naufrago(n);
    }
    printf("vita del naufrago %d: %d vita\n",n->id,n->vita);

    
} 



bool combatti(Naufrago *n,Magazzino *m,Animale nemico){
    bool finito = false;
    int dado;
    printf("il combattimento contro %s è iniziato\n",nemico.nome);
    while (n->vita > 0 && !finito){
        dado=tiraDado(6);
        printf("il dado viene tirato... Ed esce %d\n",dado);
         if (dado > nemico.cf){ // VITTORIA

            printf("il naufrago %d ha sconfitto %s,e l'accampamento guadagna +%d cibo \n",n->id,nemico.nome,nemico.cibo);
            finito = true;
            }else{
                togliVita(n,nemico.danno);
                printf("Il giocatore ha fallito il colpo e preso %d danni dal %s\n",nemico.danno,nemico.nome);
                printf("vita del naufrago %d: %d vita\n",n->id,n->vita);
            }
        
        printf("\n");
    }
    if (finito)
    {printf("il naufrago %d è rimasto con %d di vita\n",n->id,n->vita);
        if (nemico.cibo >0)
        { if(aggiungi_cibo(m,nemico.cibo)){printf("cibo aggiunto all'accampamento\n");}else{printf("errore durante l'aggiunta del cibo");}}
        
       
    }
   
    printf("\n");

}