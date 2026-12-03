================================================================================
TP1 - Matrice d'Adjacence et Coloration de Welsh-Powell
================================================================================

1. ARCHITECTURE DU PROJET
-------------------------
Le projet est structuré selon les principes de la compilation séparée en C.
Le Type Abstrait de Données de graphe matriciel est isolé dans un module
indépendant composé d'un fichier d'en-tête (.h) exposant la structure et les
prototypes publics (protégé par #ifndef / #define / #endif) et d'un fichier
source (.c) masquant ses routines algorithmiques internes via le mot-clé
"static" :

  * graph.h / graph.c
      Module issu des fichiers de départ fournis (graph0.h / graph0.c),
      implémentant la représentation d'un graphe par matrice d'adjacence
      dynamique (int **A), le calcul des degrés, le tri décroissant des sommets
      par dénombrement (static sortVerticesByDegree), l'algorithme de coloration
      de Welsh-Powell complété et corrigé, ainsi que l'exportation au format
      DOT (Graphviz).

  * main.c
      Programme principal (point d'entrée main) orchestrant les deux scénarios
      de test demandés à la Question 2 (cas optimal où le nombre de couleurs
      égale le nombre chromatique X(G), et cas sous-optimal sur graphe biparti
      piège où Welsh-Powell utilise 4 couleurs au lieu de X(G) = 2) et gérant
      les arguments de la ligne de commande (argc, argv).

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
              Debug\TP1.exe --tout
              Debug\TP1.exe --optimal
              Debug\TP1.exe --sous-optimal

          - Sous Linux / macOS :
              ./Debug/TP1 --tout
              ./Debug/TP1 --optimal
              ./Debug/TP1 --sous-optimal

      * Option 2 (Via l'interface graphique d'Eclipse) :
          Cliquez sur la flèche à côté du bouton vert "Run" -> "Run Configurations...",
          ouvrez l'onglet "Arguments", puis saisissez l'option souhaitée
          (--tout, --optimal ou --sous-optimal) dans "Program arguments".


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

  B. Exécution manuelle scénario par scénario et génération des images PNG :
      Une fois la commande "make" exécutée, lancez l'exécutable selon votre OS :

      * Sous Windows (Invite de commandes cmd.exe) :
          coloration.exe --tout
          coloration.exe --optimal
          coloration.exe --sous-optimal

      * Sous Linux / macOS :
          ./coloration --tout
          ./coloration --optimal
          ./coloration --sous-optimal

      * Convertir les fichiers .dot générés en images .png (si on a installer le logiciel Graphviz) :
          dot -Tpng graphe_optimal.dot -o graphe_optimal.png
          dot -Tpng graphe_sous_optimal.dot -o graphe_sous_optimal.png