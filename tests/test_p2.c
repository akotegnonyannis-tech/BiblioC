/* Palier 2 : catalogue dynamique, tri, dichotomie */
#include "catalogue.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static Livre livre(int n, const char *titre, int annee) {
    Livre l;
    memset(&l, 0, sizeof l);
    snprintf(l.isbn, sizeof l.isbn, "%013d", n);       /* pas forcement valide : le catalogue ne controle pas */
    snprintf(l.titre, sizeof l.titre, "%s", titre);
    strcpy(l.auteur, "X");
    l.annee = annee;
    l.exemplaires = 1;
    return l;
}

int main(void) {
    Catalogue c;
    cat_init(&c);
    assert(c.taille == 0 && c.capacite == 0 && c.data == NULL);
    cat_liberer(&c);                                    /* liberer un catalogue vide est permis */
    assert(c.data == NULL && c.taille == 0);

    /* croissance */
    size_t plus_grande = 0;
    for (int i = 0; i < 1000; i++) {
        Livre l = livre(i, "t", 2000);
        assert(cat_ajouter(&c, &l) == 0);
        assert(c.taille == (size_t) i + 1 && c.capacite >= c.taille);
        if (c.capacite != plus_grande) plus_grande = c.capacite;
    }
    assert(c.capacite < 2 * 1000 + 8);                  /* doublement, pas une capacite delirante */
    assert(strcmp(c.data[0].isbn, "0000000000000") == 0);
    assert(strcmp(c.data[999].isbn, "0000000000999") == 0);

    /* recherche sequentielle */
    assert(cat_chercher_isbn(&c, "0000000000500") == 500);
    assert(cat_chercher_isbn(&c, "0000000000000") == 0);
    assert(cat_chercher_isbn(&c, "0000000000999") == 999);
    assert(cat_chercher_isbn(&c, "1234567890123") == -1);

    /* suppression : l'ordre est conserve */
    assert(cat_supprimer_indice(&c, 0) == 0);
    assert(c.taille == 999 && strcmp(c.data[0].isbn, "0000000000001") == 0);
    assert(cat_supprimer_indice(&c, 998) == 0);          /* le dernier */
    assert(c.taille == 998 && strcmp(c.data[997].isbn, "0000000000998") == 0);
    assert(cat_supprimer_indice(&c, 500) == 0);
    assert(strcmp(c.data[500].isbn, "0000000000502") == 0);
    assert(cat_supprimer_indice(&c, 998) == -1);         /* hors limites */
    assert(c.taille == 997);
    cat_liberer(&c);

    /* tri et dichotomie */
    cat_init(&c);
    const char *titres[] = {"Zebre", "alpha", "Mu", "beta", "Omega", "gamma", "Delta"};
    int annees[] = {2001, 1999, 1999, 2010, 1980, 2005, 1999};
    for (int i = 0; i < 7; i++) {
        Livre l = livre(i, titres[i], annees[i]);
        assert(cat_ajouter(&c, &l) == 0);
    }
    cat_trier(&c, cmp_titre);
    const char *attendu[] = {"alpha", "beta", "Delta", "gamma", "Mu", "Omega", "Zebre"};
    for (int i = 0; i < 7; i++) assert(strcmp(c.data[i].titre, attendu[i]) == 0);
    assert(cat_chercher_titre_dicho(&c, "GAMMA") == 3);          /* insensible a la casse */
    assert(cat_chercher_titre_dicho(&c, "alpha") == 0);
    assert(cat_chercher_titre_dicho(&c, "zebre") == 6);
    assert(cat_chercher_titre_dicho(&c, "inconnu") == -1);
    assert(cat_chercher_titre_dicho(&c, "aaa") == -1);
    assert(cat_chercher_titre_dicho(&c, "zzz") == -1);
    cat_trier(&c, cmp_annee);
    assert(c.data[0].annee == 1980 && strcmp(c.data[1].titre, "alpha") == 0);   /* 1999 : alpha, Delta, Mu */
    assert(strcmp(c.data[2].titre, "Delta") == 0 && strcmp(c.data[3].titre, "Mu") == 0);
    assert(c.data[6].annee == 2010);
    Catalogue vide;
    cat_init(&vide);
    cat_trier(&vide, cmp_titre);                                  /* ne doit pas planter */
    assert(cat_chercher_titre_dicho(&vide, "x") == -1);
    assert(cat_chercher_isbn(&vide, "x") == -1);
    cat_liberer(&c);

    /* reserver */
    cat_init(&c);
    assert(cat_reserver(&c, 100) == 0 && c.capacite >= 100 && c.taille == 0);
    size_t cap = c.capacite;
    assert(cat_reserver(&c, 10) == 0 && c.capacite == cap);       /* jamais de reduction */
    cat_liberer(&c);

    printf("Palier 2 : OK\n");
    return 0;
}
