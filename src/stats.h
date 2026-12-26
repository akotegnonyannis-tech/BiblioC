#ifndef STATS_H
#define STATS_H

#include "catalogue.h"

#define NB_DECENNIES 8   /* 0: avant 1960 ; 1: 1960-1969 ; ... ; 6: 2010-2019 ; 7: 2020 et apres */

int decennie(int annee);

/* m[categorie][decennie] = nombre de TITRES (pas d'exemplaires) ; m est d'abord mise a zero. */
void stats_matrice(const Catalogue *c, int m[NB_CATEGORIES][NB_DECENNIES]);

void stats_afficher(const int m[NB_CATEGORIES][NB_DECENNIES]);

#endif
