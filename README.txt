============================================================
PROJET : Coloration des grands graphes reels
Graphes i6s3 - Licence L3 Info - Universite Bourgogne Europe
============================================================

------------------------------------------------------------
FICHIERS
------------------------------------------------------------

sujet.pdf
    Le sujet complet du projet.

projet3.cpp
    Le fichier principal, contient les reponses aux questions 1 a 4.

reponses/
    question1.cpp   -> Lecture des graphes DIMACS et SNAP/KONECT
    question2.cpp   -> DSATUR + stockage des ni
    question3.cpp   -> DSATUR + calcul du ratio rho
    question4.cpp   -> Comparaison des rho entre DIMACS et SNAP
    question5.cpp   -> Algorithme glouton (ordre naturel)
    original.cpp    -> Code de depart (ne compile pas, voir plus bas)
    explication.txt -> Explication detaillee de chaque question

------------------------------------------------------------
COMPILATION
------------------------------------------------------------

Pour compiler un fichier :

    clang++ -o projet3 projet3.cpp

Pour lancer :

    ./projet3

------------------------------------------------------------
UTILISATION
------------------------------------------------------------

Le programme demande deux fichiers en entree :
  - Un fichier au format DIMACS  (.col)
  - Un fichier au format SNAP ou KONECT (.txt)

Exemples de graphes DIMACS :
    https://mat.tepper.cmu.edu/COLOR/instances.html

Exemples de graphes SNAP :
    https://snap.stanford.edu/data/index.html

------------------------------------------------------------
FORMATS SUPPORTES
------------------------------------------------------------

DIMACS :
    c commentaire
    p edge n m
    e u v

SNAP / KONECT :
    # ou % pour les commentaires
    u v  (une arete par ligne)

------------------------------------------------------------
POURQUOI original.cpp NE COMPILE PAS
------------------------------------------------------------

Le code original utilisait une matrice adj[100000000][100000000]
ce qui represente 40 000 teraoctets de memoire.
Le programme crashait avant meme de demarrer.

La solution utilisee dans les autres fichiers est la liste
d'adjacence (vector<int> adj[]) qui n'utilise que la memoire
necessaire.

============================================================
