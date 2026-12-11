/**
 * @file EventiTerreni.c
 * @brief IMPLEMENTAZIONE di tutti gli eventi che possono succedere per ogni terreno su cui i.
 */

#include "Dado.h"
#include "magazzino.h"
#include "Naufrago.h"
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
#define cS 0
//Cinghiale
#define cC 4
//Giaguaro
#define cG 4

//variabili per tribonacci
static bool trovato = false;
static int sommaLivelloAlbero = 0;     

 void attivaEventoForesta(Naufrago *n,Magazzino *m){
    
    const Animale animali[] = {// array di animali,definizione in Animali.h
    {"Serpente",  danno_Serpente,  cf_Serpente,  cS},
    {"Cinghiale", danno_Cinghiale, cf_Cignhiale, cC},
    {"Giaguaro",  danno_Giauguaro,  cf_Giaguaro,  cG}};
    
    printf("il naufrago %d è entrato in una foresta\n",n->id);
    int dado = tiraDado(6);
    printf("il dado è stato tirato ed è uscito %d\n",dado);

    switch (dado)
    {
    case 1:
        aggiungi_cibo(m,2);
        printf("Il naufrago ha incontrato un albero da frutto e ottiene 2 cibo all'accampamento");
        break;
    case 2:
        aggiungi_legna(m,3);
        printf("Il naufrago ha incontrato dei tronchi caduti e ottiene 3 legna all'accampamento");
        break;
    case 3:
        consuma_cibo(m,2);
        printf("Il naufrago ha incontrato delle scimmie ladre e perde 2 cibo dall'accampamento");
        break;   

    case 4:
        printf("il naufrago ha incontrato... Un Cinghiale!!!");
        combatti(n,m,animali[1]);    
        break; 
    case 5:
        printf("il naufrago ha incontrato... Un Serpente!!!");
        combatti(n,m,animali[0]);
        break;    
    case 6:
        printf("il naufrago ha calpestato una trappola e perde 2 di vita :( ");
        togliVita(n,2);
        break;        
    default:
        printf("il dado ha generato un numero diverso da 1...6 ?????????????????????? crazy");
        break;
    }

    printf("\n");

 }

void attivaEventoSpiaggia(Naufrago *n, Magazzino *m) {

    
    printf("Il naufrago %d è arrivato su una spiaggia\n", n->id);
    int dado = tiraDado(6);
    printf("Il dado è stato tirato ed è uscito %d\n", dado);

    switch (dado)
    {
    case 1:
        printf("Conchiglie e sabbia... non c'è nulla di utile qui.");
        break;
    case 2:
        aggiungi_cibo(m, 2);
        printf("Il naufrago ha trovato dei granchi e ottiene 2 cibo all'accampamento");
        break;
    case 3:
        aggiungi_legna(m, 2);
        printf("Il naufrago ha trovato del legname spiaggiato e ottiene 2 legna all'accampamento");
        break;
    case 4:
        aggiungi_corda(m, 1);
        aggiungi_cibo(m, 1);
        printf("Il naufrago ha trovato un barile galleggiante e ottiene 1 corda e 1 cibo all'accampamento");
        break;
    case 5: {
        int danno = tiraDado(6);
        printf("Il naufrago si ferisce sugli scogli taglienti e perde %d di vita :(", danno);
        togliVita(n, danno);
        break;
    }
    case 6:
        // TODO: Aggiungere nuovo naufrago alla squadra con 6 punti salute
        printf("Un altro superstite! Nuovo naufrago trovato.");
        break;
    default:
        printf("Il dado ha generato un numero diverso da 1...6 ?????????????????????? crazy");
        break;
    }

    printf("\n");
}

void attivaEventoPalude(Naufrago *n,Magazzino *m){
    int dado = tiraDado(6);
    printf("il naufrago è entrato in una palude!\n");
    printf("il dado è stato tirato ed è uscito %d\n",dado);
        if (dado <3)
        {
            togliVita(n,2);
            printf("il naufrago è entrato in una pozza ed è stato morso dalle sanguisughe perdendo 2 di vita\n",dado);
            printf("vita del naufrago %d: %d vita\n",n->id,n->vita);
        }

    printf("all'interno della palude trova una carcassa di un animale morto da poco, +1 cibo sull'accampamento\n");
    aggiungi_cibo(m,1);
}

void attivaEventoSorgente(){
    printf("il naufrago ha trovato una sorgente!\n");
    printf("riceve +4 acqua sull'accampamento, e +2 ad ogni turno\n");//da implementare +2 ad ogni turno
}

//Luoghi speciali
void EventoRelittoNave(Naufrago *n,Magazzino *m){
    printf("il naufrago scorge un relitto di una nave abbandonata,ci entra incuriosito...\n");
    printf("All’ ingresso lo scafo instabile infligge 2 danni al Naufrago\n");
    togliVita(n,2);
    if (n->vita > 0)
    {
        printf("Il naufrago sopravvive! E ottiene l'olio e +3 legna sull'accampamento\n");
        //olio = true
        aggiungi_legna(m,3);
    }else{
         printf("Il naufrago muore sotto le macerie della nave abbandonata...\n");
         //removenaufrago(n);
    }
    

}


int trovaTribonacci(int x,int n){
    if (x == 0 || x == 1 )
    {
        trovato = true;
    }
 
    if (n == 2 || n == 3)
    {
    return 1;
    }
    if (n <= 1)
    {
    return 0;
    }

    
   sommaLivelloAlbero = trovaTribonacci(x,n-1) + trovaTribonacci(x,n-2) + trovaTribonacci(x,n-3);
        if (x == sommaLivelloAlbero)
        {
            trovato = true;
        }

   return sommaLivelloAlbero;

}

void EventoGrottaDiCorallo(Naufrago *n,Magazzino *m){
    int dado = tiraDado(500);
    printf("il giocatore entra in una misteriosa grotta,e gli salta agli occhi un iscrizione con un numero...\n");
    printf("------\n");
    printf("--%d--\n",dado);
    printf("------\n");

    trovaTribonacci(dado,13);//Tribonacci(13) = 504
    printf("sotto il numero c'è scritto: questo numero corrisponde alla sequenza del grande maestro Tribonacci?\n");
    printf("Si o No?\n");
    
    char risposta;
    scanf(" %c",&risposta);

    while (risposta != 'S' && risposta != 's' && risposta != 'N' && risposta != 'n' )
    {
        printf("il maestro tribonacci vuole una risposta concreta, sì o no?\n");
        scanf(" %c",&risposta);
    } printf("\n");

    if (risposta == 'S' || risposta == 's')
    {
        if (trovato)
        {
            printf("risposta esatta");
        }else{
            printf("risposta ERRATA");}
        
    }else{
        if (!trovato)
        {
            printf("risposta esatta");
        }else{
            printf("risposta ERRATA");}
    }
 printf("\n");
    
}
