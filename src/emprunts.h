#ifndef EMPRUNTS_H
#define EMPRUNTS_H

#include "catalogue.h"
#include "index.h"

enum { EMP_OK = 0, EMP_INCONNU = 1, EMP_INDISPONIBLE = 2, EMP_AUCUN_EMPRUNT = 3, EMP_MEMOIRE = -1 };

typedef enum { ACT_EMPRUNT, ACT_RETOUR } TypeAction;

typedef struct Action {
    TypeAction type;
    char isbn[ISBN_LEN + 1];
    struct Action *suivant;
} Action;

/* Pile d'actions (liste chainee, sommet = derniere action). */
typedef struct {
    Action *sommet;
    size_t taille;
} Pile;

void pile_init(Pile *p);
void pile_liberer(Pile *p);
int pile_empiler(Pile *p, TypeAction type, const char *isbn);   /* 0 ou -1 */
int pile_depiler(Pile *p, Action *out);                         /* 0 ou -1 si vide */

/* Chaque operation reussie est empilee dans 'historique'. */
int emprunter(Catalogue *c, const Index *ix, Pile *historique, const char *isbn);
int rendre(Catalogue *c, const Index *ix, Pile *historique, const char *isbn);

/* Annule la derniere action de l'historique. EMP_OK, ou EMP_AUCUN_EMPRUNT si rien a annuler. */
int annuler(Catalogue *c, const Index *ix, Pile *historique);

#endif
