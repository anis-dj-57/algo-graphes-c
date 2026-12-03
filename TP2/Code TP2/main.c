#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "graph.h"
#include "arbre.h"


/* ============================================================================
 * PARTIE 1 (Question 1) : CARTE DES 11 PAYS EUROPÉENS AVEC ÉTIQUETTES (TP0)
 * ============================================================================
 * Modélisation de l'Exercice 3 de la Partie A du TP0 :
 *   - Sommets (n = 11) : les 11 pays européens identifiés par leur étiquette
 *     ("Fr", "Es", "Po", "An", "It", "Au", "Su", "Al", "Lu", "Be", "PB").
 *   - Arêtes (m = 19)  : relation "partage une frontière terrestre".
 *
 * Analyse de l'optimalité de la coloration obtenue :
 *   Les 4 pays {Fr, Al, Lu, Be} partagent tous une frontière deux à deux et
 *   forment une clique K4, ce qui impose la borne inférieure w(G) >= 4.
 *   Par l'encadrement w(G) <= X(G) <= 1 + Delta(G) , comme Welsh-Powell
 *   colorie la carte avec k = 4 couleurs, on a :
 *       4 = w(G) <= X(G) <= 4  ==>  X(G) = 4.
 *   L'algorithme fournit donc ici exactement le nombre chromatique.
 */
static void testerCarteEurope(void) {
    printf("======================================================================\n");
    printf("1. COLORATION DE LA CARTE DES 11 PAYS EUROPEENS \n");
    printf("======================================================================\n");

    const char *codesPays[11] = {
        "Fr", "Es", "Po", "An", "It", "Au", "Su", "Al", "Lu", "Be", "PB"
    };

    Graph *europe = createGraph(11);
    if (europe == NULL) {
        return;
    }

    for (int i = 0; i < 11; i++) {
        setVertexLabel(europe, i, codesPays[i]);
    }

    /* Frontières de la France (0 : Fr) */
    addEdge(europe, 0, 1);  /* Fr - Es */
    addEdge(europe, 0, 3);  /* Fr - An */
    addEdge(europe, 0, 4);  /* Fr - It */
    addEdge(europe, 0, 6);  /* Fr - Su */
    addEdge(europe, 0, 7);  /* Fr - Al */
    addEdge(europe, 0, 8);  /* Fr - Lu */
    addEdge(europe, 0, 9);  /* Fr - Be */

    /* Frontières de l'Espagne (1 : Es) */
    addEdge(europe, 1, 2);  /* Es - Po */
    addEdge(europe, 1, 3);  /* Es - An */

    /* Frontières de l'Italie (4 : It) */
    addEdge(europe, 4, 6);  /* It - Su */
    addEdge(europe, 4, 5);  /* It - Au */

    /* Frontières de l'Autriche (5 : Au) */
    addEdge(europe, 5, 6);  /* Au - Su */
    addEdge(europe, 5, 7);  /* Au - Al */

    /* Frontières de la Suisse (6 : Su) */
    addEdge(europe, 6, 7);  /* Su - Al */

    /* Frontières de l'Allemagne (7 : Al) */
    addEdge(europe, 7, 8);  /* Al - Lu */
    addEdge(europe, 7, 9);  /* Al - Be */
    addEdge(europe, 7, 10); /* Al - PB */

    /* Frontières du Luxembourg (8 : Lu) et de la Belgique (9 : Be) */
    addEdge(europe, 8, 9);  /* Lu - Be */
    addEdge(europe, 9, 10); /* Be - PB */

    displayAdjacency(europe);
    displayDegres(europe);

    printf("Execution de Welsh-Powell sur les 11 pays europeens :\n");
    welshPowell(europe);

    displayColoring(europe);
    printf("Verification coloration propre : %s (Clique K4 {Fr,Al,Lu,Be} => X(G) = 4 atteint)\n",
           isProperColoring(europe) ? "VALIDE" : "ERREUR");

    dotExport(europe, "carte_europe.dot");
    freeGraph(europe);
}



/*
 * FONCTION INTERNE PRIVÉE (static) :
 * Mesure avec précision le temps CPU moyen (en millisecondes) d'une exécution
 * de welshPowellSilent(g).
 * Note : Pour les petites tailles où un seul appel dure moins d'un tick
 * d'horloge système, la fonction répète l'exécution jusqu'à atteindre un
 * seuil minimal de ticks puis divise par le nombre d'exécutions effectuées.
 */
static double mesurerTempsWelshPowell(Graph *g) {
    int nbIterations = 0;
    clock_t debut = clock();
    clock_t seuilTicks = CLOCKS_PER_SEC / 25;

    do {
        welshPowellSilent(g);
        nbIterations++;
    } while ((clock() - debut) < seuilTicks && nbIterations < 500);

    clock_t fin = clock();
    double tempsTotalMs = 1000.0 * (double)(fin - debut) / (double)CLOCKS_PER_SEC;
    return tempsTotalMs / (double)nbIterations;
}



/* ============================================================================
 * PARTIE 2 (Questions 2 & 3) : ÉTUDE DE LA COMPLEXITÉ EMPIRIQUE PAR SIMULATION
 * ============================================================================
 * Confrontation entre l'analyse théorique (Question 2) et la mesure expérimentale
 * (Algorithmique Avancée 0, slide 2) sur trois familles topologiques :
 *   1. Graphes creux (k = 3 constant) :
 *      Complexité théorique dominée par le parcours matriciel en O(n^2).
 *      Lorsque n double (2n), le temps T(n) est multiplié par ~4 (2^2).
 *   2. Graphes aléatoires d'Erdős-Rényi G(n, p = 0.25) (Algo Avancée 2, slide 2) :
 *      Le nombre de couleurs k croît en O(n / log n), d'où un exposant
 *      intermédiaire entre n^2 et n^3 (ratio de doublement compris entre 5 et 6).
 *   3. Graphes complets K_n :
 *      Chaque sommet requiert sa propre couleur (k = n). La double boucle
 *      invoque neighborUsingColor (O(n)) exactement n(n-1)/2 fois, entraînant
 *      un comportement cubique en O(n^3) (ratio de doublement ~8 = 2^3).
 */
static void testerComplexiteEmpirique(void) {
    printf("======================================================================\n");
    printf("2. ETUDE EMPIRIQUE DE LA COMPLEXITE DE WELSH-POWELL (SIMULATION)\n");
    printf("======================================================================\n");

    const int tailles[] = {100, 200, 400, 800, 1600};
    const int nbTailles = 5;

    printf("%-6s | %-18s | %-18s | %-18s\n",
           "Ordre", "Creux", "Erdos-Renyi p=0.25", "Complet K_n");
    printf("%-6s | %-18s | %-18s | %-18s\n",
           "  n  ", "Temps(ms) [Ratio]", "Temps(ms) [Ratio]", "Temps(ms) [Ratio]");
    printf("-------+--------------------+--------------------+--------------------\n");

    double prevCreux = 0.0;
    double prevErdos = 0.0;
    double prevComplet = 0.0;

    srand(42U); /* Graine fixe pour la reproductibilité des graphes d'Erdős-Rényi */

    for (int idx = 0; idx < nbTailles; idx++) {
        int n = tailles[idx];

        /* 1. Famille creuse (degré <= 4, k <= 3) */
        Graph *gCreux = createGraph(n);
        for (int i = 0; i < n; i++) {
            addEdge(gCreux, i, (i + 1) % n);
            addEdge(gCreux, i, (i + 2) % n);
        }
        double msCreux = mesurerTempsWelshPowell(gCreux);
        freeGraph(gCreux);

        /* 2. Famille Erdős-Rényi G(n, p = 0.25) */
        Graph *gErdos = createGraph(n);
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if ((rand() % 100) < 25) {
                    addEdge(gErdos, i, j);
                }
            }
        }
        double msErdos = mesurerTempsWelshPowell(gErdos);
        freeGraph(gErdos);

        /* 3. Famille complète K_n (pire cas : m = n(n-1)/2, k = n) */
        Graph *gComplet = createGraph(n);
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                addEdge(gComplet, i, j);
            }
        }
        double msComplet = mesurerTempsWelshPowell(gComplet);
        freeGraph(gComplet);

        char ratioCreux[16] = "  -  ";
        char ratioErdos[16] = "  -  ";
        char ratioComplet[16] = "  -  ";

        if (prevCreux > 0.0) {
            snprintf(ratioCreux, sizeof(ratioCreux), "x%.2f", msCreux / prevCreux);
        }
        if (prevErdos > 0.0) {
            snprintf(ratioErdos, sizeof(ratioErdos), "x%.2f", msErdos / prevErdos);
        }
        if (prevComplet > 0.0) {
            snprintf(ratioComplet, sizeof(ratioComplet), "x%.2f", msComplet / prevComplet);
        }

        printf("%6d | %8.3f ms [%5s] | %8.3f ms [%5s] | %8.3f ms [%5s]\n",
               n, msCreux, ratioCreux, msErdos, ratioErdos, msComplet, ratioComplet);

        prevCreux = msCreux;
        prevErdos = msErdos;
        prevComplet = msComplet;
    }

    printf("\n");
}


/* ============================================================================
 * PARTIE 3 : IMPLÉMENTATION DES PARCOURS D'ARBRES BINAIRES (ARBRE ÉTUDIANT)
 * ============================================================================
 * Construction exacte de l'arbre binaire fourni dans l'énoncé (11 nœuds noirs
 * A..K et 4 ronds blancs fantômes matérialisant l'orientation gauche/droite) :
 *   - Niveau 0 : Racine 'A' (n°1)
 *   - Niveau 1 : 'B' (n°2, filsG de A), 'C' (n°3, filsD de A)
 *   - Niveau 2 : 'D' (n°4, filsG de B), 'E' (n°5, filsD de B),
 *                'F' (n°6, filsG de C), 'G' (n°7, filsD de C)
 *   - Niveau 3 : 'H' (n°8, filsG de D, filsD = NULL fantôme blanc),
 *                'I' (n°9, filsG de E, filsD = NULL fantôme blanc),
 *                'J' (n°10, filsD de F, filsG = NULL fantôme blanc),
 *                'K' (n°11, filsD de G, filsG = NULL fantôme blanc).
 */
static void testerParcoursArbreEtudiant(void) {
    printf("======================================================================\n");
    printf("3. PARCOURS D'ARBRES BINAIRES SUR L'ARBRE ETUDIANT\n");
    printf("======================================================================\n");

    reinitialiserCompteurArbre();

    /* Création des 11 nœuds noirs de l'arbre */
    noeud *racine = nouvNoeud('A'); /* num = 1  */
    noeud *nB     = nouvNoeud('B'); /* num = 2  */
    noeud *nC     = nouvNoeud('C'); /* num = 3  */
    noeud *nD     = nouvNoeud('D'); /* num = 4  */
    noeud *nE     = nouvNoeud('E'); /* num = 5  */
    noeud *nF     = nouvNoeud('F'); /* num = 6  */
    noeud *nG     = nouvNoeud('G'); /* num = 7  */
    noeud *nH     = nouvNoeud('H'); /* num = 8  */
    noeud *nI     = nouvNoeud('I'); /* num = 9  */
    noeud *nJ     = nouvNoeud('J'); /* num = 10 */
    noeud *nK     = nouvNoeud('K'); /* num = 11 */

    /* Rattachement niveau 1 sous A (n°1) */
    insererFG(nB, racine, 1);
    insererFD(nC, racine, 1);

    /* Rattachement niveau 2 sous B (n°2) et C (n°3) */
    insererFG(nD, racine, 2);
    insererFD(nE, racine, 2);
    insererFG(nF, racine, 3);
    insererFD(nG, racine, 3);

    /*
     * Rattachement niveau 3 en respectant les ronds blancs fantômes :
     * - H et I sont des fils GAUCHES (leurs frères droits sont des fantômes blancs NULL)
     * - J et K sont des fils DROITS  (leurs frères gauches sont des fantômes blancs NULL)
     */
    insererFG(nH, racine, 4); /* H fils gauche de D */
    insererFG(nI, racine, 5); /* I fils gauche de E */
    insererFD(nJ, racine, 6); /* J fils droit de F  */
    insererFD(nK, racine, 7); /* K fils droit de G  */

    printf("Resultats des trois parcours en profondeur (DFS) :\n");
    printf("  * Parcours prefixe  (R-G-D) : ");
    parcoursPrefixe(racine);  /* A B D H E I C F J G K */
    printf("\n  * Parcours infixe   (G-R-D) : ");
    parcoursInfixe(racine);   /* H D B I E A F J C G K */
    printf("\n  * Parcours postfixe (G-D-R) : ");
    parcoursPostfixe(racine); /* H D I E B J F K G C A */
    printf("\n\n  * Terme parenthese (Caml)   :\n    ");
    afficherTermeParenth(racine);
    printf("\n\n");

    exporterArbreDOT(racine, "arbre_etudiant.dot");
    libererArbreBinaire(&racine);
}



/*
 * Point d'entrée du programme utilisant argc et argv pour permettre de cibler
 * une partie spécifique du TP2 en ligne de commande ou de tout exécuter par défaut.
 */
int main(int argc, char *argv[]) {
    if (argc == 1 || strcmp(argv[1], "--tout") == 0) {
        testerCarteEurope();
        testerComplexiteEmpirique();
        testerParcoursArbreEtudiant();
        return EXIT_SUCCESS;
    }

    if (strcmp(argv[1], "--europe") == 0) {
        testerCarteEurope();
    } else if (strcmp(argv[1], "--complexite") == 0) {
        testerComplexiteEmpirique();
    } else if (strcmp(argv[1], "--arbre") == 0) {
        testerParcoursArbreEtudiant();
    } else {
        fprintf(stderr, "Usage : %s [--tout | --europe | --complexite | --arbre]\n", argv[0]);
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
