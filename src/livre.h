#ifndef LIVRE_H
#define LIVRE_H

#include <stddef.h>

#define ISBN_LEN 13
#define NB_CATEGORIES 6
#define ANNEE_MIN 1450
#define ANNEE_MAX 2100

typedef struct {
    char isbn[ISBN_LEN + 1];   /* 13 chiffres + '\0' */
    char titre[80];
    char auteur[50];
    int annee;
    int categorie;             /* 0 .. NB_CATEGORIES-1 */
    int exemplaires;           /* nombre total d'exemplaires (>= 1) */
    int empruntes;             /* exemplaires actuellement empruntes (0..exemplaires) */
} Livre;

extern const char *NOMS_CATEGORIES[NB_CATEGORIES];

/* Cle de controle ISBN-13 (0..9) calculee sur les 12 premiers chiffres de 'douze'. */
int isbn_cle(const char *douze);

/* 1 si isbn est une chaine de 13 chiffres dont la cle de controle est correcte, 0 sinon. */
int isbn_valide(const char *isbn);

/* 1 si le livre est coherent. Sinon 0 et, si msg != NULL, une explication dans msg. */
int livre_valide(const Livre *l, char *msg, size_t taille_msg);

/* Comparateurs pour qsort / tri (comparaison des chaines sans tenir compte de la casse). */
int comparer_ci(const char *a, const char *b);
int cmp_titre(const void *a, const void *b);
int cmp_annee(const void *a, const void *b);          /* annee, puis titre */
int cmp_auteur_titre(const void *a, const void *b);

void livre_afficher(const Livre *l);

#endif
