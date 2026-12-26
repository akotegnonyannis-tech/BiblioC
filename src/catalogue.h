#ifndef CATALOGUE_H
#define CATALOGUE_H

#include "livre.h"
#include <stddef.h>

typedef struct {
    Livre *data;
    size_t taille;      /* nombre de livres */
    size_t capacite;    /* nombre de livres que 'data' peut contenir */
} Catalogue;

typedef int (*Comparateur)(const void *, const void *);

void cat_init(Catalogue *c);
void cat_liberer(Catalogue *c);                 /* libere data et remet a zero */

/* Garantit capacite >= n. 0 si ok, -1 si memoire insuffisante (catalogue inchange). */
int cat_reserver(Catalogue *c, size_t n);

/* Ajoute a la fin (sans verifier les doublons). La capacite double quand c'est plein.
   0 si ok, -1 si memoire insuffisante (catalogue inchange). */
int cat_ajouter(Catalogue *c, const Livre *l);

/* Recherche sequentielle. Indice du livre, ou -1 si absent. */
long cat_chercher_isbn(const Catalogue *c, const char *isbn);

/* Supprime le livre d'indice i en conservant l'ordre des autres. 0 si ok, -1 si i invalide. */
int cat_supprimer_indice(Catalogue *c, size_t i);

void cat_trier(Catalogue *c, Comparateur cmp);

/* Recherche dichotomique par titre (comparaison insensible a la casse).
   Precondition : catalogue trie avec cmp_titre. Indice ou -1. */
long cat_chercher_titre_dicho(const Catalogue *c, const char *titre);

#endif
