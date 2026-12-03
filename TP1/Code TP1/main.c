#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "graph.h"


/* ============================================================================
 * CAS 1 (Question 2) : GRAPHE OÙ WELSH-POWELL ATTEINT LE NOMBRE CHROMATIQUE
 * ============================================================================
 * Démarche de construction de l'exemple :
 * D'après la slide 18 du cours d'Algorithmique Avancée 0, le nombre chromatique
 * X(G) d'un graphe est encadré par :
 *     w(G) <= X(G) <= 1 + Delta(G)
 *
 * Nous construisons un graphe G1 d'ordre n = 8 (15 arêtes) représentant
 * un réseau d'antennes relais articulé autour d'un cœur dense de 4 stations
 * {0, 1, 2, 3} toutes mutuellement interférentes (clique K_4, donc w(G1) = 4),
 * entouré de 4 stations périphériques {4, 5, 6, 7}.
 *
 * Les degrés valent : d(0)=5, d(1)=5, d(2)=5, d(3)=4, d(4)=3, d(5)=3, d(6)=3, d(7)=2.
 * Bien que la borne supérieure autorise jusqu'à 1 + Delta(G1) = 6 couleurs,
 * Welsh-Powell traite en priorité les sommets de la clique centrale {0, 1, 2, 3}
 * et parvient à réutiliser chacune de leurs 4 couleurs sur la périphérie :
 *   - Couleur 0 : {0, 5}
 *   - Couleur 1 : {1, 6}
 *   - Couleur 2 : {2, 7}
 *   - Couleur 3 : {3, 4}
 * On obtient k = 4 couleurs. Or w(G1)=4 <= X(G1) <= 4, d'où X(G1) = 4 :
 * la coloration produite est prouvée minimale.
 */
static void testerCasOptimal(void) {
    printf("======================================================================\n");
    printf("CAS 1 : GRAPHE A NOYAU COMPLET K4 (OPTIMAL : 4 COULEURS = X(G))\n");
    printf("======================================================================\n");

    Graph *g1 = createGraph(8);
    if (g1 == NULL) {
        return;
    }

    /* 1. Cœur complet K4 sur les sommets {0, 1, 2, 3} -> impose w(G1) >= 4 */
    addEdge(g1, 0, 1);
    addEdge(g1, 0, 2);
    addEdge(g1, 0, 3);
    addEdge(g1, 1, 2);
    addEdge(g1, 1, 3);
    addEdge(g1, 2, 3);

    /* 2. Sommets périphériques {4, 5, 6, 7} rattachés au cœur */
    addEdge(g1, 4, 0);
    addEdge(g1, 4, 1);
    addEdge(g1, 4, 2);

    addEdge(g1, 5, 1);
    addEdge(g1, 5, 3);
    addEdge(g1, 5, 6);

    addEdge(g1, 6, 2);
    addEdge(g1, 6, 7);

    addEdge(g1, 7, 0);

    displayAdjacency(g1);
    displayDegres(g1);

    printf("Execution de Welsh-Powell sur G1 :\n");
    welshPowell(g1);

    displayColoring(g1);
    printf("Verification coloration propre : %s\n",
           isProperColoring(g1) ? "VALIDE (X(G1) = 4 atteint)" : "ERREUR");

    dotExport(g1, "graphe_optimal.dot");
    freeGraph(g1);
}



/* ============================================================================
 * CAS 2 (Question 2) : GRAPHE OÙ WELSH-POWELL DONNE UN NOMBRE DE COULEURS
 *                      NETTEMENT SUPÉRIEUR AU NOMBRE CHROMATIQUE X(G)
 * ============================================================================
 * Démarche de construction de l'exemple :
 * Pour démontrer les limites de l'heuristique gloutonne par degrés décroissants
 * nous concevons un graphe biparti piège G2 d'ordre n = 10 à degrés
 * étagés (4, 3 et 1).
 *
 * 1. Garantie que X(G2) = 2 (Graphe biparti, Algorithmique Avancée 4, slide 6) :
 *    On partitionne les 10 sommets en deux ensembles indépendants :
 *      - Partition U (sommets pairs)   = {0, 2, 4, 6, 8}
 *      - Partition V (sommets impairs) = {1, 3, 5, 7, 9}
 *    Toute arête de G2 relie exclusivement un sommet pair (dans U) à un sommet
 *    impair (dans V). Il est donc 2-coloriable de façon évidente en attribuant
 *    la couleur 0 à tous les sommets pairs et la couleur 1 à tous les impairs :
 *    son nombre chromatique exact est X(G2) = 2.
 *
 * 2. Mécanisme du piège tendu au tri par degrés décroissants :
 *    - Les 8 premiers sommets {0..7} forment une couronne bipartie à 4 paliers
 *      (0,1), (2,3), (4,5), (6,7) où chaque sommet pair u(i) est relié à tous les
 *      impairs v(j) de {1,3,5,7} sauf son vis-à-vis direct (i != j).
 *    - Pour forcer Welsh-Powell à traiter le couple (0, 1) en toute première
 *      priorité sans ambiguïté de tri, on greffe deux sommets satellites pendants :
 *      le sommet 9 (impair) sur 0, et le sommet 8 (pair) sur 1.
 *    - Ainsi, 0 et 1 deviennent les uniques sommets de degré maximal Delta(G2) = 4,
 *      tandis que {2, 3, 4, 5, 6, 7} sont de degré 3 et {8, 9} de degré 1.
 *    - Welsh-Powell sélectionne donc 0 en premier (Couleur 0), puis attribue
 *      immédiatement cette même Couleur 0 à 1 (car 0 et 1 ne sont pas reliés).
 *      Or, le couple {0, 1} domine l'intégralité du graphe : la Couleur 0 est
 *      instantanément grillée pour les 8 autres sommets ! Le piège se répète en
 *      cascade sur (2, 3) puis (4, 5) et enfin (6, 7), consommant 4 couleurs
 *      (soit le double du nombre chromatique X(G2) = 2).
 */
static void testerCasSousOptimal(void) {
    printf("======================================================================\n");
    printf("CAS 2 : GRAPHE BIPARTI PIEGE A DEGRES ETAGES (4 COULEURS AU LIEU DE 2)\n");
    printf("======================================================================\n");

    Graph *g2 = createGraph(10);
    if (g2 == NULL) {
        return;
    }

    /* Connexions croisées du palier (0, 1) vers les paliers inférieurs */
    addEdge(g2, 0, 3);
    addEdge(g2, 0, 5);
    addEdge(g2, 0, 7);
    addEdge(g2, 1, 2);
    addEdge(g2, 1, 4);
    addEdge(g2, 1, 6);

    /* Connexions croisées entre les paliers (2, 3), (4, 5) et (6, 7) */
    addEdge(g2, 2, 5);
    addEdge(g2, 2, 7);
    addEdge(g2, 3, 4);
    addEdge(g2, 3, 6);
    addEdge(g2, 4, 7);
    addEdge(g2, 5, 6);

    /* Sommets satellites 8 (pair) et 9 (impair) gonflant le degré de 0 et 1 à 4 */
    addEdge(g2, 0, 9);
    addEdge(g2, 1, 8);

    displayAdjacency(g2);
    displayDegres(g2);

    printf("Execution de Welsh-Powell sur G2 :\n");
    welshPowell(g2);

    displayColoring(g2);
    printf("Verification coloration propre : %s (Mais 4 couleurs utilisees pour X(G2) = 2 !)\n",
           isProperColoring(g2) ? "VALIDE" : "ERREUR");

    dotExport(g2, "graphe_sous_optimal.dot");
    freeGraph(g2);
}



/*
 * Point d'entrée du programme utilisant argc et argv pour permettre de cibler
 * un scénario particulier en ligne de commande ou de tout exécuter par défaut.
 */
int main(int argc, char *argv[]) {
    if (argc == 1 || strcmp(argv[1], "--tout") == 0) {
        testerCasOptimal();
        testerCasSousOptimal();
        return EXIT_SUCCESS;
    }

    if (strcmp(argv[1], "--optimal") == 0) {
        testerCasOptimal();
    } else if (strcmp(argv[1], "--sous-optimal") == 0) {
        testerCasSousOptimal();
    } else {
        fprintf(stderr, "Usage : %s [--tout | --optimal | --sous-optimal]\n", argv[0]);
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
