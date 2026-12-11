#include "tipi.h"

#ifndef NAUFRAGHI_C_RISORSE_H
#define NAUFRAGHI_C_RISORSE_H

bool inizializza_magazzino(Magazzino *p);
bool aggiungi_cibo(Magazzino *p, int quantita);
bool aggiungi_acqua(Magazzino *p, int quantita);
bool aggiungi_legna(Magazzino *p, int quantita);
bool aggiungi_corda(Magazzino *p, int quantita);
bool consuma_cibo(Magazzino *p, int quantita);
bool consuma_acqua(Magazzino *p, int quantita);
bool consuma_legna(Magazzino *p, int quantita);
bool consuma_corda(Magazzino *p, int quantita);
bool aggiungi_infuso_erbe(Magazzino *p, int quantita);
bool consuma_infuso_erbe(Magazzino *p, int quantita);
bool mostraMagazzino(const Magazzino *p);

bool inizializza_attrezzi(Attrezzi *a);
bool aggiungi_rete_pesci(Attrezzi *a);
bool aggiungi_cisterna(Attrezzi *a);
const Attrezzi *mostraAttrezzi_dev(const Attrezzi *a);
bool mostraAttrezzi_user(const Attrezzi *a);

bool inizializza_oggetti_faro(Oggetti_Faro *o);
bool aggiungi_olio_lampada(Oggetti_Faro *o);
bool aggiungi_lente_faro(Oggetti_Faro *o);
bool aggiungi_chiave_faro(Oggetti_Faro *o);
const Oggetti_Faro *mostraOggettiFaro_dev(const Oggetti_Faro *o);
bool mostraOggettiFaro_user(const Oggetti_Faro *o);

bool costruisci_corda(Magazzino *m);
bool prepara_infuso(Magazzino *m);
bool costruisci_rete_pesci(Magazzino *m, Attrezzi *a);
bool costruisci_cisterna(Magazzino *m, Attrezzi *a);

#endif //NAUFRAGHI_C_RISORSE_H