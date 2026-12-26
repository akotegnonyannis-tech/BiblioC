#ifndef PERSISTANCE_H
#define PERSISTANCE_H

#include "catalogue.h"
#include <stdio.h>

typedef struct {
    int lues;         /* lignes lues (hors lignes vides) */
    int importees;
    int rejetees;
} RapportImport;

/* Analyse UNE ligne CSV (elle est modifiee). 1 si le livre est valide, 0 sinon avec la
   raison dans msg. Reutilisee par l'import et par la commande "ajouter". */
int csv_parser_ligne(char *ligne, Livre *l, char *msg, size_t taille_msg);

/* Format CSV, une ligne par livre :  isbn;titre;auteur;annee;categorie;exemplaires
   Une ligne invalide (nombre de champs, nombre mal forme, livre incoherent, ISBN deja present)
   est rejetee : le numero de ligne et la raison sont ecrits dans 'rejets' (si non NULL).
   Les livres importes sont ajoutes au catalogue (empruntes = 0).
   0 si le fichier a ete traite, -1 s'il est impossible a ouvrir. */
int csv_importer(Catalogue *c, const char *chemin, FILE *rejets, RapportImport *rapport);

/* 0 si ok, -1 en cas d'erreur d'ouverture ou d'ecriture. */
int csv_exporter(const Catalogue *c, const char *chemin);

/* Format binaire : en-tete (magic "BIBC", version, taille d'un Livre, nombre de livres)
   suivi des livres. L'ecriture passe par "<chemin>.tmp" puis rename : un echec ne detruit
   jamais l'ancien fichier.   0 si ok, -1 en cas d'erreur. */
int bin_sauver(const Catalogue *c, const char *chemin);

/* Remplace le contenu du catalogue par celui du fichier.
   0 ok ; -1 fichier introuvable / erreur de lecture ; -2 format invalide ou fichier tronque.
   En cas d'echec le catalogue est laisse inchange. */
int bin_charger(Catalogue *c, const char *chemin);

#endif
