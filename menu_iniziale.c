#include <stdio.h>     
#include <stdlib.h>   
#include <string.h>   
#include <stdbool.h>  

void mostra_crediti(){ // funzione di stampa dei crediti (x menu iniziale)

printf("\n--------------------------------------------\n");
printf("|    ||||   CREDITI DI NAUFRAGHI ||||      |\n");
printf("--------------------------------------------\n");
printf("|  Progetto sviluppato da:                 |\n\n");
printf("|   -LORENZO GIUDICE                       |\n\n");
printf("|   -STEFANO ASSENZO                       |\n\n");
printf("|   -NICOLA PELLIZZARI                     |\n\n");
printf("|   -NICOLO DI GREGORIO                    |\n\n");
printf("--------------------------------------------\n");
printf("|    |||| GRAZIE PER AVER GIOCATO ||||     |\n");
printf("-------------------------------------------\n\n");


}//fine funzione crediti

void stampa_menu_iniziale(bool sblocca_trucco) { //funzione di stampa menu iniziale

        printf("\n--------------------------------- \n");
        printf(" |||| --- MENU INIZIALE --- ||||    \n");
        printf("---------------------------------\n");
        printf("1. Nuova Partita\n");
        printf("2. Crediti\n");

if(sblocca_trucco==true){

 printf("3. Trucchi\n");
 printf("4. Esci\n");

}else{

 printf("3. Esci\n");

}
        printf("---------------------------------\n");

}//fine funzione stampa menu iniziale




void menu_iniziale(){  //inizio funzione menu iniziale


    char scelta;
    char attiva_trucco[10]="...---..."; //(sos in morse)
    bool sblocca_trucco=false;
    int indice_trucco=0;
    bool scelta_valida=false;

 stampa_menu_iniziale(sblocca_trucco); //prima stampa senza trucchi



        do{ //inizio ciclo do while

            if(sblocca_trucco==true){

                printf("Inserisci una delle opzioni presenti nel menu (1-4): \n");
            }else{

        printf("Inserisci una delle opzioni presenti nel menu (1-3): \n");

            }

        //controllo che scelta sia effettivamente tra 1 e 3

        scanf(" %c",&scelta); 

        if(scelta=='.' || scelta=='-'){  //inizio a digitare il codice per i trucchi

              if(scelta==attiva_trucco[indice_trucco]){ //se il carattere inserito è uguale al rispettivo pezzo di trucco

              indice_trucco++;

              if(indice_trucco==9){ //se tutti i caratteri corrispondono al trucco

              sblocca_trucco= true;
              indice_trucco=0; //riazzero l'indice

              printf("---!TRUCCHI SBLOCCATI!--- \n");
              stampa_menu_iniziale(sblocca_trucco);

              }

              }else{ //sequenza sbagliata ricomincia

             indice_trucco=0;

              }


              }else{ //non sto piu digitando il codice per i trucchi

                indice_trucco=0; //non sto piu digitando codice quindi interrotto

        if(sblocca_trucco==false){ //trucchi non sbloccati

        if (scelta!= '1' && scelta!= '2' && scelta!= '3' ) {
            printf("\nErrore: inserisci un numero valido tra 1 e 3\n");
        scelta_valida=false;
            
        }else{

scelta_valida=true; //numero tra 1 e 3

        }

    }else{ //trucchi sbloccati

if (scelta!= '1' && scelta!= '2' && scelta!= '3' && scelta!='4' ) {
            printf("\nErrore: inserisci un numero valido tra 1 e 4\n");
        scelta_valida=false;
            
        }else{

scelta_valida=true; //numero tra 1 e 3

        }

    }
}

        //fine ciclo while
    }while(scelta_valida==false);  //ripeti inserimento del numero finche la scelta non è valida

       



        switch (scelta) {

            //scelta 1:nuova partita
            case '1':
                printf("\nAvvio di una nuova partita...\n");
                break;
           
           //scelta 2:crediti 
            case '2':
                mostra_crediti();
                break;

         //scelta 3: trucchi/uscita dal gioco
            case '3':

            if(sblocca_trucco==true){

            printf("Apertura del menu dei trucchi... \n");

            }else{

                 char scelta1;

        do {
          printf("Stai lasciando l'isola, perderai i tuoi progressi.\n Sei sicuro di procedere? [S/N]: ");

         scanf(" %c", &scelta1);

        if (scelta1 != 'S' && scelta1 != 's' && scelta1 != 'N' && scelta1 != 'n') {

        printf("\nErrore: inserisci la lettera 'S' oppure la lettera  'N'.\n");

        }

       } while (scelta1 != 'S' && scelta1 != 's' && scelta1 != 'N' && scelta1 != 'n');

      if (scelta1=='S' || scelta1=='s') {

    printf("--Grazie di aver giocato! Alla prossima partita!-- \n");

} 

            }

                break;

            case '4':

            if (sblocca_trucco == true) {

                char scelta2;

        do {
          printf("Stai lasciando l'isola, perderai i tuoi progressi.\n Sei sicuro di procedere? [S/N]: ");

         scanf(" %c", &scelta2);

        if (scelta2 != 'S' && scelta2 != 's' && scelta2 != 'N' && scelta2 != 'n') {

        printf("\nErrore: inserisci la lettera 'S' oppure la lettera  'N'.\n");

        }

       } while (scelta2 != 'S' && scelta2 != 's' && scelta2 != 'N' && scelta2 != 'n');

      if (scelta2=='S' || scelta2=='s') {

    printf("--Grazie di aver giocato! Alla prossima partita!-- \n");

} 

            } else {

                printf("\nErrore: opzione non disponibile.\n");
            }
            break;


        //

            
        }

    } //fine funzione menu iniziale












    //main 

    int main(void){

 menu_iniziale();





// 


        return 0;
    }

    

