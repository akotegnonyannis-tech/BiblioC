/* Palier 4 : table de hachage */
#include "index.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    assert(hacher("") == 5381UL);
    assert(hacher("a") == 5381UL * 33 + 'a');
    assert(hacher("ab") == (5381UL * 33 + 'a') * 33 + 'b');

    Index ix;
    assert(index_init(&ix, 4) == 0);
    assert(ix.nb_seaux == 4 && ix.nb_elements == 0);
    assert(index_chercher(&ix, "9780306406157") == -1);
    assert(index_inserer(&ix, "9780306406157", 42) == 0);
    assert(index_chercher(&ix, "9780306406157") == 42);
    assert(index_inserer(&ix, "9780306406157", 7) == 1);          /* doublon refuse, rien ne change */
    assert(index_chercher(&ix, "9780306406157") == 42 && ix.nb_elements == 1);

    /* beaucoup d'insertions : redimensionnement, aucune cle perdue */
    char cle[ISBN_LEN + 1];
    for (int i = 0; i < 10000; i++) {
        snprintf(cle, sizeof cle, "%013d", i);
        assert(index_inserer(&ix, cle, (size_t) i) == 0);
    }
    assert(ix.nb_elements == 10001);
    assert(ix.nb_seaux > 4);
    assert(4 * ix.nb_elements <= 3 * ix.nb_seaux + 3);               /* facteur de charge borne a 0,75 */
    for (int i = 0; i < 10000; i++) {
        snprintf(cle, sizeof cle, "%013d", i);
        assert(index_chercher(&ix, cle) == i);
    }
    assert(index_chercher(&ix, "0000000099999") == -1);
    assert(index_chercher(&ix, "9780306406157") == 42);              /* l'ancienne cle est toujours la */
    index_liberer(&ix);
    assert(ix.seaux == NULL);

    /* reconstruction apres modification du catalogue */
    Catalogue c;
    cat_init(&c);
    for (int i = 0; i < 100; i++) {
        Livre l;
        memset(&l, 0, sizeof l);
        snprintf(l.isbn, sizeof l.isbn, "%013d", i);
        strcpy(l.titre, "t");
        cat_ajouter(&c, &l);
    }
    assert(index_init(&ix, 8) == 0);
    assert(index_reconstruire(&ix, &c) == 0);
    assert(ix.nb_elements == 100 && index_chercher(&ix, "0000000000050") == 50);
    cat_supprimer_indice(&c, 10);                                    /* les indices decalent... */
    assert(index_chercher(&ix, "0000000000050") == 50);              /* ...l'index est donc perime */
    assert(index_reconstruire(&ix, &c) == 0);
    assert(ix.nb_elements == 99);
    assert(index_chercher(&ix, "0000000000050") == 49);
    assert(index_chercher(&ix, "0000000000010") == -1);
    assert(index_reconstruire(&ix, &c) == 0 && ix.nb_elements == 99);   /* idempotent */
    index_liberer(&ix);
    cat_liberer(&c);

    /* un seul seau : toutes les cles en collision, tout doit fonctionner (chainage) */
    assert(index_init(&ix, 1) == 0);
    index_liberer(&ix);

    printf("Palier 4 : OK\n");
    return 0;
}
