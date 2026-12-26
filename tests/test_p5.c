/* Palier 5 : emprunts, pile d'annulation, statistiques */
#include "emprunts.h"
#include "stats.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static void ajouter(Catalogue *c, Index *ix, const char *isbn, int cat, int annee, int exemplaires) {
    Livre l;
    memset(&l, 0, sizeof l);
    strcpy(l.isbn, isbn);
    strcpy(l.titre, "t");
    strcpy(l.auteur, "a");
    l.categorie = cat;
    l.annee = annee;
    l.exemplaires = exemplaires;
    assert(cat_ajouter(c, &l) == 0);
    assert(index_inserer(ix, isbn, c->taille - 1) == 0);
}

int main(void) {
    /* pile */
    Pile p;
    pile_init(&p);
    Action a;
    assert(pile_depiler(&p, &a) == -1);
    assert(pile_empiler(&p, ACT_EMPRUNT, "9780306406157") == 0);
    assert(pile_empiler(&p, ACT_RETOUR, "9780131103627") == 0);
    assert(p.taille == 2);
    assert(pile_depiler(&p, &a) == 0 && a.type == ACT_RETOUR && strcmp(a.isbn, "9780131103627") == 0);
    assert(pile_depiler(&p, &a) == 0 && a.type == ACT_EMPRUNT && strcmp(a.isbn, "9780306406157") == 0);
    assert(pile_depiler(&p, &a) == -1 && p.taille == 0);
    for (int i = 0; i < 100; i++) assert(pile_empiler(&p, ACT_EMPRUNT, "9780306406157") == 0);
    pile_liberer(&p);                                                /* valgrind doit rester muet */
    assert(p.taille == 0 && p.sommet == NULL);

    /* emprunts */
    Catalogue c;
    Index ix;
    Pile h;
    cat_init(&c);
    index_init(&ix, 8);
    pile_init(&h);
    ajouter(&c, &ix, "9780306406157", 0, 1999, 2);
    ajouter(&c, &ix, "9780131103627", 1, 1988, 1);
    assert(emprunter(&c, &ix, &h, "9780306406157") == EMP_OK && c.data[0].empruntes == 1);
    assert(emprunter(&c, &ix, &h, "9780306406157") == EMP_OK && c.data[0].empruntes == 2);
    assert(emprunter(&c, &ix, &h, "9780306406157") == EMP_INDISPONIBLE && c.data[0].empruntes == 2);
    assert(emprunter(&c, &ix, &h, "9999999999999") == EMP_INCONNU);
    assert(rendre(&c, &ix, &h, "9780131103627") == EMP_AUCUN_EMPRUNT);
    assert(rendre(&c, &ix, &h, "9999999999999") == EMP_INCONNU);
    assert(h.taille == 2);                                            /* les echecs ne sont pas empiles */
    assert(rendre(&c, &ix, &h, "9780306406157") == EMP_OK && c.data[0].empruntes == 1);
    assert(h.taille == 3);

    /* annulation : on defait dans l'ordre inverse */
    assert(annuler(&c, &ix, &h) == EMP_OK && c.data[0].empruntes == 2);      /* annule le retour */
    assert(annuler(&c, &ix, &h) == EMP_OK && c.data[0].empruntes == 1);      /* annule 2e emprunt */
    assert(annuler(&c, &ix, &h) == EMP_OK && c.data[0].empruntes == 0);
    assert(annuler(&c, &ix, &h) == EMP_AUCUN_EMPRUNT);
    assert(h.taille == 0);
    pile_liberer(&h);
    index_liberer(&ix);

    /* statistiques : matrice categorie x decennie */
    assert(decennie(1950) == 0 && decennie(1959) == 0 && decennie(1960) == 1 && decennie(1999) == 4);
    assert(decennie(2019) == 6 && decennie(2020) == 7 && decennie(2100) == 7 && decennie(1450) == 0);
    Catalogue s;
    cat_init(&s);
    index_init(&ix, 8);
    ajouter(&s, &ix, "9780306406157", 0, 1999, 1);
    ajouter(&s, &ix, "9780131103627", 0, 1995, 1);
    ajouter(&s, &ix, "9780000020000", 3, 2024, 5);
    ajouter(&s, &ix, "9780000020376", 5, 1955, 1);
    int m[NB_CATEGORIES][NB_DECENNIES];
    for (int i = 0; i < NB_CATEGORIES; i++) for (int j = 0; j < NB_DECENNIES; j++) m[i][j] = 99;   /* poubelle */
    stats_matrice(&s, m);
    assert(m[0][4] == 2 && m[3][7] == 1 && m[5][0] == 1);
    int total = 0;
    for (int i = 0; i < NB_CATEGORIES; i++) for (int j = 0; j < NB_DECENNIES; j++) total += m[i][j];
    assert(total == 4);                                                       /* titres et non exemplaires */
    index_liberer(&ix);
    cat_liberer(&s);
    cat_liberer(&c);

    printf("Palier 5 : OK\n");
    return 0;
}
