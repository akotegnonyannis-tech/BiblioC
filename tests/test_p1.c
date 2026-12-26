/* Palier 1 : modele et validation */
#include "livre.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static Livre exemple(void) {
    Livre l;
    memset(&l, 0, sizeof l);
    strcpy(l.isbn, "9780306406157");
    strcpy(l.titre, "Un titre");
    strcpy(l.auteur, "Un auteur");
    l.annee = 2001;
    l.categorie = 2;
    l.exemplaires = 3;
    l.empruntes = 1;
    return l;
}

int main(void) {
    /* ISBN */
    assert(isbn_valide("9780306406157"));
    assert(isbn_valide("9780131103627"));
    assert(!isbn_valide("9780306406158"));      /* mauvaise cle */
    assert(!isbn_valide("978030640615"));       /* 12 chiffres */
    assert(!isbn_valide("97803064061570"));     /* 14 chiffres */
    assert(!isbn_valide("97803064O6157"));      /* une lettre O */
    assert(!isbn_valide(""));
    assert(!isbn_valide(NULL));
    assert(isbn_cle("978030640615") == 7);
    assert(isbn_cle("978013110362") == 7);
    assert(isbn_cle("000000000000") == 0);

    /* livre_valide */
    char msg[64];
    Livre l = exemple();
    assert(livre_valide(&l, msg, sizeof msg) == 1);
    l = exemple(); l.isbn[12] = '8';  assert(!livre_valide(&l, msg, sizeof msg) && msg[0] != '\0');
    l = exemple(); l.titre[0] = '\0'; assert(!livre_valide(&l, msg, sizeof msg));
    l = exemple(); l.auteur[0] = '\0'; assert(!livre_valide(&l, msg, sizeof msg));
    l = exemple(); l.annee = 1449;    assert(!livre_valide(&l, msg, sizeof msg));
    l = exemple(); l.annee = 2101;    assert(!livre_valide(&l, msg, sizeof msg));
    l = exemple(); l.annee = 1450;    assert(livre_valide(&l, msg, sizeof msg));
    l = exemple(); l.categorie = -1;  assert(!livre_valide(&l, msg, sizeof msg));
    l = exemple(); l.categorie = NB_CATEGORIES; assert(!livre_valide(&l, msg, sizeof msg));
    l = exemple(); l.exemplaires = 0; l.empruntes = 0; assert(!livre_valide(&l, msg, sizeof msg));
    l = exemple(); l.empruntes = 4;   assert(!livre_valide(&l, msg, sizeof msg));
    l = exemple(); l.empruntes = -1;  assert(!livre_valide(&l, msg, sizeof msg));
    l = exemple(); assert(livre_valide(&l, NULL, 0) == 1);          /* msg facultatif */
    l = exemple(); l.annee = 0;       assert(livre_valide(&l, NULL, 0) == 0);

    /* comparaisons */
    assert(comparer_ci("abc", "ABC") == 0);
    assert(comparer_ci("abc", "abd") < 0);
    assert(comparer_ci("b", "A") > 0);
    assert(comparer_ci("ab", "abc") < 0);
    assert(comparer_ci("", "a") < 0);
    Livre a = exemple(), b = exemple();
    strcpy(a.titre, "alpha"); strcpy(b.titre, "Beta");
    assert(cmp_titre(&a, &b) < 0 && cmp_titre(&b, &a) > 0);
    a.annee = 1990; b.annee = 1990;
    assert(cmp_annee(&a, &b) < 0);              /* meme annee : titre */
    b.annee = 1980;
    assert(cmp_annee(&a, &b) > 0);
    strcpy(a.auteur, "Zed"); strcpy(b.auteur, "Abel");
    assert(cmp_auteur_titre(&a, &b) > 0);
    strcpy(b.auteur, "zed");
    assert(cmp_auteur_titre(&a, &b) < 0);       /* meme auteur : titre */

    printf("Palier 1 : OK\n");
    return 0;
}
