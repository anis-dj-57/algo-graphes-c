================================================================================
TP4 - Correction de Codes IA (Welsh-Powell) et Complexité Multi-Echelle
================================================================================

1. ARCHITECTURE DU PROJET
-------------------------
Le projet est structuré selon les principes de la compilation séparée en C.
Le Type Abstrait de Données de graphe matriciel dynamique est isolé dans un
module indépendant composé d'un fichier d'en-tête (.h) exposant la structure et
les prototypes publics (protégé par #ifndef / #define / #endif) et d'un fichier
source (.c) masquant ses routines algorithmiques internes via le mot-clé
"static" :

  * graph.h / graph.c
      Module implémentant la représentation d'un graphe par matrice d'adjacence
      dynamique sur le tas (int **A) capable de monter en charge jusqu'à
      N = 10 000 sommets (contrairement à la matrice statique MAX_VERTICES = 100
      sur la pile générée par ChatGPT). Contient le calcul des degrés, le tri
      décroissant par dénombrement (static sortVerticesByDegree),
      l'algorithme de Welsh-Powell complet et corrigé (static runWelshPowellCore),
      le générateur de graphes aléatoires d'Erdős-Rényi G(N, p) ainsi que les
      fonctions d'évaluation de l'empreinte mémoire exacte.

  * main.c
      Programme principal (point d'entrée main) orchestrant le benchmark
      multi-échelle par ordre de grandeur logarithmique (N = 10, 100, 1 000,
      10 000) sur les graphes aléatoires d'Erdős-Rényi G(N, p = 0.10), mesurant
      simultanément la complexité spatiale (cases et octets) et la complexité
      temporelle (opérations IC et temps CPU) avec export CSV (complexite_tp4.csv)
      et mode de mesure unitaire compatible avec la commande UNIX "time".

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
              Debug\TP4.exe --benchmark
              Debug\TP4.exe --taille 10000

          - Sous Linux / macOS :
              ./Debug/TP4 --benchmark
              ./Debug/TP4 --taille 10000

      * Option 2 (Via l'interface graphique d'Eclipse) :
          Cliquez sur la flèche à côté du bouton vert "Run" -> "Run Configurations...",
          ouvrez l'onglet "Arguments", puis saisissez l'option souhaitée
          (--benchmark ou --taille 10000) dans "Program arguments".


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

  B. Exécution manuelle et mesure via la commande UNIX "time" :
      Une fois la commande "make" exécutée, lancez l'exécutable selon votre OS :

      * Sous Windows (Invite de commandes cmd.exe) :
          tp4.exe --benchmark
          tp4.exe --taille 10000

      * Sous Linux / macOS (avec mesure via la commande système "time") :
          time ./tp4 --benchmark
          time ./tp4 --taille 10
          time ./tp4 --taille 100
          time ./tp4 --taille 1000
          time ./tp4 --taille 10000