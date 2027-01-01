#include "index.h"
#include <stdlib.h>
#include <string.h>

static int rehacher(Index *ix, size_t nouvelle_taille) {
    Noeud **nouveaux = calloc(nouvelle_taille, sizeof(Noeud *));
    if (!nouveaux) return -1;

    for (size_t i = 0; i < ix->nb_seaux; i++) {
        Noeud *courant = ix->seaux[i];
        while (courant) {
            Noeud *suivant = courant->suivant;
            size_t idx = (size_t)(hacher(courant->isbn) % nouvelle_taille);
            courant->suivant = nouveaux[idx];
            nouveaux[idx] = courant;
            courant = suivant;
        }
    }

    free(ix->seaux);
    ix->seaux = nouveaux;
    ix->nb_seaux = nouvelle_taille;
    return 0;
}

unsigned long hacher(const char *s) {
    unsigned long h = 5381UL;
    if (!s) return h;

    for (const unsigned char *p = (const unsigned char *)s; *p; p++) {
        h = ((h << 5) + h) + (unsigned long)(*p);
    }
    return h;
}

int index_init(Index *ix, size_t nb_seaux) {
    if (!ix || nb_seaux == 0) return -1;

    ix->seaux = calloc(nb_seaux, sizeof(Noeud *));
    if (!ix->seaux) return -1;

    ix->nb_seaux = nb_seaux;
    ix->nb_elements = 0;
    return 0;
}

void index_liberer(Index *ix) {
    if (!ix) return;

    for (size_t i = 0; i < ix->nb_seaux; i++) {
        Noeud *courant = ix->seaux[i];
        while (courant) {
            Noeud *suivant = courant->suivant;
            free(courant);
            courant = suivant;
        }
    }

    free(ix->seaux);
    ix->seaux = NULL;
    ix->nb_seaux = 0;
    ix->nb_elements = 0;
}

int index_inserer(Index *ix, const char *isbn, size_t pos) {
    if (!ix || !ix->seaux || ix->nb_seaux == 0 || !isbn) return -1;

    size_t idx = (size_t)(hacher(isbn) % ix->nb_seaux);
    for (Noeud *courant = ix->seaux[idx]; courant; courant = courant->suivant) {
        if (strcmp(courant->isbn, isbn) == 0) return 1;
    }

    if ((ix->nb_elements + 1) * 4 > ix->nb_seaux * 3) {
        if (rehacher(ix, ix->nb_seaux * 2) != 0) return -1;
        idx = (size_t)(hacher(isbn) % ix->nb_seaux);
    }

    Noeud *nouveau = malloc(sizeof(Noeud));
    if (!nouveau) return -1;

    strncpy(nouveau->isbn, isbn, ISBN_LEN);
    nouveau->isbn[ISBN_LEN] = '\0';
    nouveau->pos = pos;
    nouveau->suivant = ix->seaux[idx];
    ix->seaux[idx] = nouveau;
    ix->nb_elements++;
    return 0;
}

long index_chercher(const Index *ix, const char *isbn) {
    if (!ix || !ix->seaux || ix->nb_seaux == 0 || !isbn) return -1;

    size_t idx = (size_t)(hacher(isbn) % ix->nb_seaux);
    for (Noeud *courant = ix->seaux[idx]; courant; courant = courant->suivant) {
        if (strcmp(courant->isbn, isbn) == 0) return (long)courant->pos;
    }
    return -1;
}

int index_reconstruire(Index *ix, const Catalogue *c) {
    if (!ix || !c) return -1;

    size_t cap = ix->nb_seaux > 0 ? ix->nb_seaux : 16;
    Index temp;
    if (index_init(&temp, cap) != 0) return -1;

    for (size_t i = 0; i < c->taille; i++) {
        if (index_inserer(&temp, c->data[i].isbn, i) < 0) {
            index_liberer(&temp);
            return -1;
        }
    }

    index_liberer(ix);
    *ix = temp;
    return 0;
}