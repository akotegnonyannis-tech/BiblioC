#ifndef INDEX_H
#define INDEX_H

#include "catalogue.h"
#include <stddef.h>

/* Table de hachage ISBN -> indice dans le catalogue, avec chainage separe. */
typedef struct Noeud {
    char isbn[ISBN_LEN + 1];
    size_t pos;
    struct Noeud *suivant;
} Noeud;

typedef struct {
    Noeud **seaux;          /* tableau de nb_seaux listes chainees */
    size_t nb_seaux;
    size_t nb_elements;
} Index;

unsigned long hacher(const char *s);            /* djb2 : h = 5381 ; h = h*33 + c */

/* 0 si ok, -1 si memoire insuffisante. nb_seaux >= 1. */
int index_init(Index *ix, size_t nb_seaux);
void index_liberer(Index *ix);

/* Associe isbn -> pos. Redimensionne (x2, rehachage) quand nb_elements > 0.75 * nb_seaux.
   0 si ok, 1 si l'ISBN existait deja (rien n'est modifie), -1 si memoire insuffisante. */
int index_inserer(Index *ix, const char *isbn, size_t pos);

/* Indice associe a isbn, ou -1. */
long index_chercher(const Index *ix, const char *isbn);

/* Vide l'index puis le reconstruit a partir du catalogue (apres suppression/tri). 0 ou -1. */
int index_reconstruire(Index *ix, const Catalogue *c);

#endif
