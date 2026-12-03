================================================================================
TP0 (PARTIE B) - Des Listes aux Graphes
================================================================================

1. ARCHITECTURE DU PROJET
-------------------------
Le projet est structuré selon les principes de la compilation séparée en C.
Chaque Type Abstrait de Données est isolé dans un module indépendant
composé d'un fichier d'en-tête (.h) exposant les structures et prototypes
publics (protégé par #ifndef / #define / #endif) et d'un fichier source (.c)
masquant ses fonctions utilitaires internes via le mot-clé "static" :

  * liste.h / liste.c
      Module de liste doublement chaînée avec cellule sentinelle appliqué à la
      représentation d'une forme polygonale (TD 11).

  * arbre.h / arbre.c
      Module d'arbres binaires chaînés et parcours récursifs préfixe / infixe
      / postfixe (TD 12), complété par l'extension aux arbres génériques k-aires
      (représentation Premier-Fils / Frère-Suivant doublement chaînée).

  * graphe.h / graphe.c
      Module d'extension aux graphes quelconques (orientés ou non, valués)
      utilisant des listes doublement chaînées de successeurs et prédécesseurs.

  * maListe.c
      Programme principal (point d'entrée main) orchestrant les scénarios de
      test et gérant les arguments de la ligne de commande (argc, argv).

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
              Debug\TP0.exe --tout
              Debug\TP0.exe --liste
              Debug\TP0.exe --arbre
              Debug\TP0.exe --graphe

          - Sous Linux / macOS :
              ./Debug/TP0 --tout
              ./Debug/TP0 --liste
              ./Debug/TP0 --arbre
              ./Debug/TP0 --graphe

      * Option 2 (Via l'interface graphique d'Eclipse) :
          Cliquez sur la flèche à côté du bouton vert "Run" -> "Run Configurations...",
          ouvrez l'onglet "Arguments", puis saisissez l'option souhaitée
          (--tout, --liste, --arbre ou --graphe) dans "Program arguments".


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

  B. Exécution manuelle module par module :
      Une fois la commande "make" exécutée, lancez l'exécutable selon votre OS :

      * Sous Windows (Invite de commandes cmd.exe) :
          maListe.exe --tout
          maListe.exe --liste
          maListe.exe --arbre
          maListe.exe --graphe

      * Sous Linux / macOS :
          ./maListe --tout
          ./maListe --liste
          ./maListe --arbre
          ./maListe --graphe