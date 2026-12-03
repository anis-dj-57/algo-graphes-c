================================================================================
TP2 - Suite de Welsh-Powell, Complexite Empirique et Parcours d'Arbres Binaires
================================================================================

1. ARCHITECTURE DU PROJET
-------------------------
Le projet est structuré selon les principes de la compilation séparée en C.
Chaque Type Abstrait de Données est isolé dans un module indépendant composé
d'un fichier d'en-tête (.h) exposant la structure et les prototypes publics
(protégé par #ifndef / #define / #endif) et d'un fichier source (.c) masquant
ses routines utilitaires internes via le mot-clé "static" :

  * graph.h / graph.c
      Module de graphe représenté par matrice d'adjacence dynamique (int **A)
      enrichi d'un tableau dynamique d'étiquettes textuelles (char **labels)
      pour nommer les sommets (Question 1 : carte des 11 pays européens).
      Contient le calcul des degrés, le tri décroissant par dénombrement en O(n),
      l'algorithme de Welsh-Powell avec étiquettes, l'exportation DOT (Graphviz)
      ainsi que la version silencieuse welshPowellSilent pour l'étude de la
      complexité empirique (Questions 2 et 3).

  * arbre.h / arbre.c
      Module d'arbres binaires chaînés repris du TP0 (TD 12), implémentant la
      construction par greffe gauche/droite (en distinguant les nœuds noirs réels
      des ronds blancs "fantômes" représentés par NULL), les trois parcours
      récursifs en profondeur (préfixe, infixe, postfixe), la notation Caml
      parenthésée et l'exportation DOT de l'arbre étudiant.

  * main.c
      Programme principal (point d'entrée main) orchestrant les trois volets du
      TP2 (coloration de la carte d'Europe, simulation empirique de complexité,
      et parcours de l'arbre binaire étudiant) via les arguments de la ligne de
      commande (argc, argv).

  * Makefile
      Fichier d'automatisation de la compilation séparée (.c -> .o) et de
      l'édition de liens vers l'exécutable final (compatible Windows et Linux).


2. MÉTHODE 1 : COMPILATION ET EXÉCUTION VIA ECLIPSE IDE
-------------------------------------------------------
Si le projet est ouvert dans Eclipse IDE, la chaîne de compilation interne
génère automatiquement l'exécutable dans le sous-dossier "Debug".

  A. Compiler le projet :
      Cliquez sur l'icône "Marteau" (Build) dans la barre d'outils d'Eclipse.

  B. Exécuter le programme :
      * Option 1 (Via le terminal intégré à la racine du projet) :
          - Sous Windows (cmd.exe) :
              Debug\TP2.exe --tout
              Debug\TP2.exe --europe
              Debug\TP2.exe --complexite
              Debug\TP2.exe --arbre

          - Sous Linux / macOS :
              ./Debug/TP2 --tout
              ./Debug/TP2 --europe
              ./Debug/TP2 --complexite
              ./Debug/TP2 --arbre

      * Option 2 (Via l'interface graphique d'Eclipse) :
          Cliquez sur la flèche à côté du bouton vert "Run" -> "Run Configurations...",
          ouvrez l'onglet "Arguments", puis saisissez l'option souhaitée
          (--tout, --europe, --complexite ou --arbre) dans "Program arguments".


3. MÉTHODE 2 : COMPILATION ET EXÉCUTION VIA LE MAKEFILE (TERMINAL)
------------------------------------------------------------------
Le Makefile détecte automatiquement le système d'exploitation (Windows ou Linux)
et adapte le compilateur ainsi que les commandes de nettoyage.

  A. Commandes de compilation (identiques sous Windows et Linux) :
      Ouvrez un terminal à la racine du projet et tapez :

      * Compiler le projet (génère les .o puis l'exécutable) :
          make

      * Compiler et lancer immédiatement tous les tests (Universel Windows/Linux) :
          make run

      * Supprimer les fichiers objets intermédiaires (.o) :
          make clean

      * Nettoyer intégralement le répertoire (fichiers .o et exécutable) :
          make mrproper

  B. Exécution manuelle module par module et génération des images PNG :
      Une fois la commande "make" exécutée, lancez l'exécutable selon votre OS :

      * Sous Windows (Invite de commandes cmd.exe) :
          tp2.exe --tout
          tp2.exe --europe
          tp2.exe --complexite
          tp2.exe --arbre

      * Sous Linux / macOS :
          ./tp2 --tout
          ./tp2 --europe
          ./tp2 --complexite
          ./tp2 --arbre

      * Convertir les fichiers .dot générés en images .png (avec Graphviz) :
          dot -Tpng carte_europe.dot -o carte_europe.png
          dot -Tpng arbre_etudiant.dot -o arbre_etudiant.png