#include "magazzino.h"

#include <stddef.h>

bool aggiungi_cibo(Magazzino *p, int quantita) {
    if (quantita > 0 && p != NULL) {
        p->cibo += quantita;
        return true;
    }

    return false;
}

bool aggiungi_acqua(Magazzino *p, int quantita) {
    if (quantita > 0 && p != NULL) {
        p->acqua += quantita;
        return true;
    }

    return false;
}

bool aggiungi_legna(Magazzino *p, int quantita) {
    if (quantita > 0 && p != NULL) {
        p->legna += quantita;
        return true;
    }

    return false;
}

bool aggiungi_corda(Magazzino *p, int quantita) {
    if (quantita > 0 && p != NULL) {
        p->corda += quantita;
        return true;
    }

    return false;
}

bool consuma_cibo(Magazzino *p, int quantita) {
    if (quantita > 0 && p != NULL) {
        if (p->cibo >= quantita) {
            p->cibo -= quantita;
            return true;
        }
    }

    return false;
}

bool consuma_acqua(Magazzino *p, int quantita) {
    if (quantita > 0 && p != NULL) {
        if (p->acqua >= quantita) {
            p->acqua -= quantita;
            return true;
        }
    }

    return false;
}

bool consuma_legna(Magazzino *p, int quantita) {
    if (quantita > 0 && p != NULL) {
        if (p->legna >= quantita) {
            p->legna -= quantita;
            return true;
        }
    }

    return false;
}

bool consuma_corda(Magazzino *p, int quantita) {
    if (quantita > 0 && p != NULL) {
        if (p->corda >= quantita) {
            p->corda -= quantita;
            return true;
        }
    }

    return false;
}