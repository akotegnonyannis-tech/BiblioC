#!/usr/bin/env python3
"""Genere data/livres.csv : 200 livres valides + 12 lignes volontairement invalides."""
import random

random.seed(2026)
mots = ["Algorithmes", "Programmation", "Reseaux", "Systemes", "Analyse", "Algebre", "Probabilites",
        "Histoire", "Poesie", "Roman", "Physique", "Chimie", "Introduction", "Methodes", "Principes",
        "Langage", "Donnees", "Securite", "Optimisation", "Geometrie"]
complements = ["modernes", "appliques", "pour tous", "avances", "en pratique", "et societe", "du Benin",
               "d'Afrique", "numeriques", "fondamentaux", "illustres", "par l'exemple"]
auteurs = ["Kouassi A.", "Dossou M.", "Houngbo F.", "Ndiaye S.", "Traore B.", "Adjovi C.", "Okafor E.",
           "Diallo K.", "Tchibozo P.", "Hounkpatin G.", "Kone Y.", "Mensah R."]


def cle(douze):
    s = sum(int(c) * (1 if i % 2 == 0 else 3) for i, c in enumerate(douze))
    return (10 - s % 10) % 10


def isbn(n):
    d = "978" + "%09d" % (2000 + 37 * n)
    return d + str(cle(d))


lignes = []
vus = set()
for n in range(200):
    i = isbn(n)
    vus.add(i)
    titre = "%s %s %d" % (random.choice(mots), random.choice(complements), n)
    lignes.append("%s;%s;%s;%d;%d;%d" % (i, titre, random.choice(auteurs), random.randint(1955, 2025),
                                          random.randint(0, 5), random.randint(1, 4)))
rejets = [
    isbn(300)[:-1] + str((int(isbn(300)[-1]) + 1) % 10) + ";Cle fausse 1;Test A.;2000;1;1",
    isbn(301)[:-1] + str((int(isbn(301)[-1]) + 3) % 10) + ";Cle fausse 2;Test A.;2001;1;1",
    "97800000000A9;ISBN avec lettre;Test A.;2001;1;1",
    isbn(302) + ";Trop peu de champs;Test A.;2001;1",
    isbn(303) + ";Trop de champs;Test A.;2001;1;1;extra",
    isbn(304) + ";Annee texte;Test A.;deux mille;1;1",
    isbn(305) + ";Annee absurde;Test A.;1200;1;1",
    isbn(306) + ";Categorie inconnue;Test A.;2001;9;1",
    isbn(307) + ";Categorie texte;Test A.;2001;x;1",
    isbn(308) + ";Exemplaires negatifs;Test A.;2001;1;-2",
    lignes[10],            # doublon exact d'un ISBN deja present
    lignes[20].replace(lignes[20].split(";")[1], "Autre titre meme ISBN"),
]
tout = lignes[:50] + rejets[:6] + lignes[50:120] + rejets[6:] + lignes[120:]
with open("data/livres.csv", "w", encoding="ascii", newline="\n") as f:
    f.write("\n".join(tout) + "\n")
print(len(lignes), "valides,", len(rejets), "invalides,", len(tout), "lignes")
