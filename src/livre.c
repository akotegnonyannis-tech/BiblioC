#include "livre.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>

const char *NOMS_CATEGORIES[NB_CATEGORIES] = {
    "Informatique",
    "Mathematiques",
    "Physique",
    "Litterature",
    "Histoire",
    "Autre"
};

int isbn_cle(const char *douze) {
    int somme = 0;
    for (int i = 0; i < 12; i++) {
        int chiffre = douze[i] - '0';
        int poids = (i % 2 == 0) ? 1 : 3;
        somme += chiffre * poids;
    }
    return (10 - (somme % 10)) % 10;
}

int isbn_valide(const char *isbn) {
    if (isbn == NULL || strlen(isbn) != ISBN_LEN) {
        return 0;
    }
    for (int i = 0; i < ISBN_LEN; i++) {
        if (isbn[i] < '0' || isbn[i] > '9') {
            return 0;
        }
    }
    return (isbn_cle(isbn) == (isbn[12] - '0')) ? 1 : 0;
}

static void ecrire_erreur(char *msg, size_t taille_msg, const char *texte) {
    if (msg != NULL && taille_msg > 0) {
        snprintf(msg, taille_msg, "%s", texte);
    }
}

int livre_valide(const Livre *l, char *msg, size_t taille_msg) {
    if (l == NULL) {
        ecrire_erreur(msg, taille_msg, "Pointeur livre NULL");
        return 0;
    }
    if (!isbn_valide(l->isbn)) {
        ecrire_erreur(msg, taille_msg, "ISBN-13 invalide");
        return 0;
    }
    if (l->titre[0] == '\0') {
        ecrire_erreur(msg, taille_msg, "Le titre ne peut pas etre vide");
        return 0;
    }
    if (l->auteur[0] == '\0') {
        ecrire_erreur(msg, taille_msg, "L'auteur ne peut pas etre vide");
        return 0;
    }
    if (l->annee < ANNEE_MIN || l->annee > ANNEE_MAX) {
        ecrire_erreur(msg, taille_msg, "Annee hors bornes (1450..2100)");
        return 0;
    }
    if (l->categorie < 0 || l->categorie >= NB_CATEGORIES) {
        ecrire_erreur(msg, taille_msg, "Categorie invalide");
        return 0;
    }
    if (l->exemplaires < 1) {
        ecrire_erreur(msg, taille_msg, "Nombre d'exemplaires insuffisant (< 1)");
        return 0;
    }
    if (l->empruntes < 0 || l->empruntes > l->exemplaires) {
        ecrire_erreur(msg, taille_msg, "Nombre d'emprunts incoherent");
        return 0;
    }
    return 1;
}

int comparer_ci(const char *a, const char *b) {
    size_t i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        int ca = tolower((unsigned char)a[i]);
        int cb = tolower((unsigned char)b[i]);
        if (ca != cb) {
            return ca - cb;
        }
        i++;
    }
    return tolower((unsigned char)a[i]) - tolower((unsigned char)b[i]);
}

int cmp_titre(const void *a, const void *b) {
    const Livre *la = (const Livre *)a;
    const Livre *lb = (const Livre *)b;
    return comparer_ci(la->titre, lb->titre);
}

int cmp_annee(const void *a, const void *b) {
    const Livre *la = (const Livre *)a;
    const Livre *lb = (const Livre *)b;
    if (la->annee != lb->annee) {
        return (la->annee < lb->annee) ? -1 : 1;
    }
    return comparer_ci(la->titre, lb->titre);
}

int cmp_auteur_titre(const void *a, const void *b) {
    const Livre *la = (const Livre *)a;
    const Livre *lb = (const Livre *)b;
    int res = comparer_ci(la->auteur, lb->auteur);
    if (res != 0) {
        return res;
    }
    return comparer_ci(la->titre, lb->titre);
}

void livre_afficher(const Livre *l) {
    if (l == NULL) return;
    const char *cat = (l->categorie >= 0 && l->categorie < NB_CATEGORIES)
                          ? NOMS_CATEGORIES[l->categorie]
                          : "Inconnue";
    printf("[%s] \"%s\" - %s (%d) [%s] (%d/%d dispo)\n",
           l->isbn, l->titre, l->auteur, l->annee, cat,
           l->exemplaires - l->empruntes, l->exemplaires);
}
