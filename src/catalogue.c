#include "catalogue.h"

#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <limits.h>

void cat_init(Catalogue *c)
{
    if (c == NULL)
        return;

    c->data = NULL;
    c->taille = 0;
    c->capacite = 0;
}

void cat_liberer(Catalogue *c)
{
    if (c == NULL)
        return;

    free(c->data);

    c->data = NULL;
    c->taille = 0;
    c->capacite = 0;
}

int cat_reserver(Catalogue *c, size_t n)
{
    if (c == NULL)
        return -1;

    if (n <= c->capacite)
        return 0;

    if (n > SIZE_MAX / sizeof(Livre))
        return -1;

    Livre *temp = realloc(c->data, n * sizeof(Livre));

    if (temp == NULL)
        return -1;

    c->data = temp;
    c->capacite = n;

    return 0;
}

int cat_ajouter(Catalogue *c, const Livre *l)
{
    if (c == NULL || l == NULL)
        return -1;

    if (c->taille == c->capacite) {

        size_t nouvelle_capacite;

        if (c->capacite == 0) {
            nouvelle_capacite = 8;
        } else {
            if (c->capacite > SIZE_MAX / 2)
                return -1;

            nouvelle_capacite = c->capacite * 2;
        }

        if (cat_reserver(c, nouvelle_capacite) != 0)
            return -1;
    }

    c->data[c->taille] = *l;
    c->taille++;

    return 0;
}

long cat_chercher_isbn(const Catalogue *c, const char *isbn)
{
    if (c == NULL || isbn == NULL)
        return -1;

    for (size_t i = 0; i < c->taille; i++) {

        if (strcmp(c->data[i].isbn, isbn) == 0) {

            if (i > LONG_MAX)
                return -1;

            return (long)i;
        }
    }

    return -1;
}


int cat_supprimer_indice(Catalogue *c, size_t i)
{
    if (c == NULL || i >= c->taille)
        return -1;

    if (i < c->taille - 1) {

        memmove(
            &c->data[i],
            &c->data[i + 1],
            (c->taille - i - 1) * sizeof(Livre)
        );
    }

    c->taille--;

    return 0;
}

void cat_trier(Catalogue *c, Comparateur cmp)
{
    if (c == NULL || cmp == NULL || c->taille < 2)
        return;

    qsort(
        c->data,
        c->taille,
        sizeof(Livre),
        cmp
    );
}

long cat_chercher_titre_dicho(
    const Catalogue *c,
    const char *titre
)
{
    if (c == NULL || titre == NULL)
        return -1;

    size_t gauche = 0;
    size_t droite = c->taille;

    while (gauche < droite) {

        size_t milieu = gauche + (droite - gauche) / 2;

        int resultat = comparer_ci(
            c->data[milieu].titre,
            titre
        );

        if (resultat == 0) {

            if (milieu > LONG_MAX)
                return -1;

            return (long)milieu;

        } else if (resultat < 0) {

            gauche = milieu + 1;

        } else {

            droite = milieu;
        }
    }

    return -1;
}