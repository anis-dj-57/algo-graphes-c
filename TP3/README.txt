================================================================================
TP3 - Listes Chainees, Matrice Linearisee et Coloration de Welsh-Powell
================================================================================

1. ARCHITECTURE DU PROJET
-------------------------
Le projet est structure selon les principes de la compilation separee en C.
Chaque Type Abstrait de Donnees est isole dans un module independant compose
d'un fichier d'en-tete (.h) exposant les structures et prototypes publics
(protege par #ifndef / #define / #endif) et d'un fichier source (.c) :

  * arbre.h / arbre.c (Question 1 - Heritage du TP0)
      Module illustrant le passage de la structure d'arbre binaire chaine
      a un arbre quelconque k-aire (structure noeudGen) grace a une liste 
      doublement chainee de fratrie (premierFils, dernierFils, frereSuiv, frerePrec).

  * graphnimp.h / graphnimp.c (Question 1 - Heritage du TP0)
      Module generalisant le chainage aux graphes quelconques (orientes ou non,
      values) en dissociant le tableau dynamique des sommets de leurs listes
      doublement chainees de successeurs et predecesseurs (arcAdj).

  * graph.h / graph.c (Question 2 - Refonte du TP1)
      Module refondu remplacant la matrice d'adjacence 2D (int **A) par une
      matrice d'adjacence linearisee 1D (int *A avec n^2 indices contigus
      accessibles via u * n + v), integrant le calcul des degres par tranches
      contigues, le tri decroissant par denombrement en O(n), l'algorithme de
      coloration de Welsh-Powell et l'exportation au format DOT (Graphviz).

  * main.c
      Programme principal (point d'entree main) orchestrant la demonstration
      des structures chainees (Question 1) ainsi que la coloration de la carte
      des 11 pays europeens par Welsh-Powell linearise (Question 2),
      tout en gerant les arguments de la ligne de commande (argc, argv).

  * Makefile
      Fichier d'automatisation de la compilation separee (.c -> .o) et de
      l'edition de liens vers l'executable final (compatible Windows et Linux).


2. METHODE 1 : COMPILATION ET EXECUTION VIA ECLIPSE IDE
-------------------------------------------------------
Si le projet est ouvert dans Eclipse IDE, la chaine de compilation interne
genere automatiquement l'executable dans le sous-dossier "Debug".

  A. Compiler le projet :
      Cliquez sur l'icone "Marteau" (Build) dans la barre d'outils d'Eclipse.

  B. Executer le programme :
      * Option 1 (Via le terminal integre a la racine du projet) :
          - Sous Windows (cmd.exe) :
              Debug\TP3.exe --tout
              Debug\TP3.exe --q1
              Debug\TP3.exe --q2

          - Sous Linux / macOS :
              ./Debug/TP3 --tout
              ./Debug/TP3 --q1
              ./Debug/TP3 --q2

      * Option 2 (Via l'interface graphique d'Eclipse) :
          Cliquez sur la fleche a cote du bouton vert "Run" -> "Run Configurations...",
          ouvrez l'onglet "Arguments", puis saisissez l'option souhaitee
          (--tout, --q1 ou --q2) dans "Program arguments".


3. METHODE 2 : COMPILATION ET EXECUTION VIA LE MAKEFILE (TERMINAL)
------------------------------------------------------------------
Le Makefile detecte automatiquement le systeme d'exploitation (Windows ou Linux)
et adapte le compilateur ainsi que les commandes de nettoyage.

  A. Commandes de compilation (identiques sous Windows et Linux) :
      Ouvrez un terminal a la racine du projet et tapez :

      * Compiler le projet (genere les .o puis l'executable) :
          make

      * Compiler et lancer immediatement tous les tests (Universel Windows/Linux) :
          make run

      * Supprimer les fichiers objets intermediaires (.o) :
          make clean

      * Nettoyer integralement le repertoire (fichiers .o et executable) :
          make mrproper

  B. Execution manuelle question par question et generation de l'image PNG :
      Une fois la commande "make" executee, lancez l'executable selon votre OS :

      * Sous Windows (Invite de commandes cmd.exe) :
          tp3.exe --tout
          tp3.exe --q1
          tp3.exe --q2

      * Sous Linux / macOS :
          ./tp3 --tout
          ./tp3 --q1
          ./tp3 --q2

      * Convertir le fichier .dot genere en image .png (avec Graphviz) :
          dot -Tpng carte_europe.dot -o carte_europe.png