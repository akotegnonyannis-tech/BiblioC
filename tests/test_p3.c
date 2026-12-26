/* Palier 3 : persistance CSV et binaire (a lancer depuis la racine du projet) */
#include "persistance.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void ecrire(const char *chemin, const char *texte) {
    FILE *f = fopen(chemin, "w");
    assert(f != NULL);
    fputs(texte, f);
    fclose(f);
}

static long taille_fichier(const char *chemin) {
    FILE *f = fopen(chemin, "rb");
    assert(f != NULL);
    fseek(f, 0, SEEK_END);
    long t = ftell(f);
    fclose(f);
    return t;
}

int main(void) {
    Catalogue c;
    RapportImport r;
    cat_init(&c);

    /* import du jeu de donnees fourni : 212 lignes, dont 12 invalides */
    FILE *rej = fopen("build/rejets.txt", "w");
    assert(rej != NULL);
    assert(csv_importer(&c, "data/livres.csv", rej, &r) == 0);
    fclose(rej);
    assert(r.lues == 212 && r.importees == 200 && r.rejetees == 12);
    assert(c.taille == 200);
    long i = cat_chercher_isbn(&c, "9780000020000");
    assert(i == 0 && strcmp(c.data[i].titre, "Systemes et societe 0") == 0 && c.data[i].annee == 2020);
    assert(c.data[i].empruntes == 0);
    assert(csv_importer(&c, "data/livres.csv", NULL, &r) == 0);    /* 2e import : tout est doublon */
    assert(r.importees == 0 && r.rejetees == 212 && c.taille == 200);
    assert(csv_importer(&c, "data/n_existe_pas.csv", NULL, &r) == -1);

    /* cas particuliers d'import */
    Catalogue d;
    cat_init(&d);
    ecrire("build/t1.csv", "\n9780306406157;Titre;Auteur;2001;2;3\r\n\n9780131103627;Sans fin de ligne;Auteur;1988;0;1");
    assert(csv_importer(&d, "build/t1.csv", NULL, &r) == 0);
    assert(r.lues == 2 && r.importees == 2 && d.taille == 2);          /* lignes vides ignorees, \r\n gere */
    assert(strcmp(d.data[0].titre, "Titre") == 0 && d.data[0].exemplaires == 3);
    assert(strcmp(d.data[1].titre, "Sans fin de ligne") == 0);
    cat_liberer(&d);
    cat_init(&d);
    ecrire("build/t2.csv", "9780306406157;Titre;Auteur;2001;2;3x\n9780306406157;Titre;Auteur;2001;2;\n");
    assert(csv_importer(&d, "build/t2.csv", NULL, &r) == 0);
    assert(r.lues == 2 && r.importees == 0 && r.rejetees == 2);        /* "3x" et champ vide : nombres mal formes */
    cat_liberer(&d);

    /* export puis reimport : aller-retour identique */
    assert(csv_exporter(&c, "build/export.csv") == 0);
    cat_init(&d);
    assert(csv_importer(&d, "build/export.csv", NULL, &r) == 0);
    assert(r.rejetees == 0 && d.taille == c.taille);
    for (size_t k = 0; k < c.taille; k++) {
        assert(strcmp(c.data[k].isbn, d.data[k].isbn) == 0);
        assert(strcmp(c.data[k].titre, d.data[k].titre) == 0);
        assert(c.data[k].annee == d.data[k].annee && c.data[k].categorie == d.data[k].categorie);
    }
    cat_liberer(&d);
    assert(csv_exporter(&c, "build/inexistant/export.csv") == -1);

    /* binaire : aller-retour */
    c.data[3].empruntes = 1;
    assert(bin_sauver(&c, "build/test.bib") == 0);
    assert(taille_fichier("build/test.bib") > 200 * (long) sizeof(Livre));
    assert(fopen("build/test.bib.tmp", "rb") == NULL);                 /* pas de fichier temporaire restant */
    cat_init(&d);
    assert(bin_charger(&d, "build/test.bib") == 0);
    assert(d.taille == 200);
    for (size_t k = 0; k < 200; k++) {
        assert(strcmp(c.data[k].isbn, d.data[k].isbn) == 0 && c.data[k].empruntes == d.data[k].empruntes);
        assert(strcmp(c.data[k].titre, d.data[k].titre) == 0);
    }
    cat_liberer(&d);

    /* binaire : catalogue vide */
    Catalogue vide;
    cat_init(&vide);
    assert(bin_sauver(&vide, "build/vide.bib") == 0);
    cat_init(&d);
    assert(bin_charger(&d, "build/vide.bib") == 0 && d.taille == 0);
    cat_liberer(&d);

    /* binaire : fichiers abimes -> le catalogue de destination n'est PAS modifie */
    assert(bin_charger(&c, "build/n_existe_pas.bib") == -1);
    ecrire("build/faux.bib", "ceci n'est pas un fichier BiblioC, c'est du texte ordinaire pour tester");
    assert(bin_charger(&c, "build/faux.bib") == -2);
    ecrire("build/court.bib", "BIB");
    assert(bin_charger(&c, "build/court.bib") == -2);
    {   /* fichier tronque : on recopie la moitie d'un bon fichier */
        long t = taille_fichier("build/test.bib");
        FILE *src = fopen("build/test.bib", "rb"), *dst = fopen("build/tronque.bib", "wb");
        assert(src && dst);
        char *buf = malloc((size_t) t / 2);
        assert(buf && fread(buf, 1, (size_t) t / 2, src) == (size_t) t / 2);
        fwrite(buf, 1, (size_t) t / 2, dst);
        free(buf);
        fclose(src);
        fclose(dst);
    }
    assert(bin_charger(&c, "build/tronque.bib") == -2);
    assert(c.taille == 200 && strcmp(c.data[0].isbn, "9780000020000") == 0);
    {   /* octet de donnees corrompu : un ISBN devient invalide */
        FILE *f = fopen("build/test.bib", "r+b");
        assert(f != NULL);
        fseek(f, 16 + 5, SEEK_SET);                                     /* dans l'ISBN du 1er livre */
        fputc('Z', f);
        fclose(f);
    }
    assert(bin_charger(&c, "build/test.bib") == -2);
    assert(c.taille == 200);

    /* sauvegarde atomique : un echec ne detruit pas l'ancien fichier */
    assert(bin_sauver(&c, "build/inexistant/x.bib") == -1);
    cat_liberer(&c);
    printf("Palier 3 : OK\n");
    return 0;
}
