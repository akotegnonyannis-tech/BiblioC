BiblioC - kit de demarrage
==========================
src/*.h      en-tetes FOURNIS (ne pas modifier les signatures) : a vous d'ecrire les .c correspondants
src/main.c   squelette a completer au palier 5
tests/       un fichier de tests par palier (test_p1.c ... test_p5.c)
data/        livres.csv (212 lignes dont 12 invalides) et le script qui l'a genere
scenario.txt exemple de session pour tester le programme complet (valgrind, ASan)

Commandes utiles (depuis ce dossier) :
  make test P=1        compile et lance les tests du palier 1 (idem P=2 ... P=5)
  make test            tous les tests
  make                 compile le programme ./biblioc
  make asan            version AddressSanitizer + UBSan : ./biblioc_asan < scenario.txt
  valgrind --leak-check=full ./biblioc < scenario.txt
  make clean

Les tests ne prouvent pas que votre code est juste : ils verifient seulement ce qu'ils testent.
Ajoutez vos propres cas (tests/test_perso.c) ; ils seront regardes a la soutenance.
