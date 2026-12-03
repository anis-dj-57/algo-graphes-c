#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "arbre.h"
#include "graphnimp.h"
#include "graph.h"


/* ============================================================================
 * QUESTION 1 : TRANSFORMATION DE L'ARBRE BINAIRE EN ARBRE QUELCONQUE k-AIRE
 *              PUIS EN GRAPHE QUELCONQUE PAR LISTES DOUBLEMENT CHAINEES
 * ============================================================================ */

static void testerQuestion1StructuresChainees(void) {
    printf("======================================================================\n");
    printf("QUESTION 1 : DE L'ARBRE BINAIRE A L'ARBRE k-AIRE ET AU GRAPHE CHAINE\n");
    printf("======================================================================\n\n");

    reinitialiserCompteurArbre();

    /* 1. Rappel du point de depart (TP0) : Arbre binaire a 2 pointeurs fixes */
    printf("--- 1.1 Structure initiale : Arbre binaire (filsG / filsD) ---\n");
    noeud *arbreBin = nouvNoeud('B'); /* num = 1 */
    insererFG(nouvNoeud('A'), arbreBin, 1);
    insererFD(nouvNoeud('O'), arbreBin, 1);
    insererFG(nouvNoeud('R'), arbreBin, 1);
    insererFD(nouvNoeud('V'), arbreBin, 4);

    printf("  Parcours prefixe  : ");
    parcoursPrefixe(arbreBin);
    printf("\n  Notation triplet  : ");
    afficherTermeParenth(arbreBin);
    printf("\n\n");
    libererArbreBinaire(&arbreBin);

    /* 2. Premiere transformation : Arbre quelconque k-aire (noeudGen) */
    printf("--- 1.2 Transformation 1 : Arbre quelconque k-aire (noeudGen) ---\n");
    noeudGen *racineK = nouvNoeudGen('R');
    noeudGen *fX = nouvNoeudGen('X');
    noeudGen *fY = nouvNoeudGen('Y');
    noeudGen *fZ = nouvNoeudGen('Z');

    ajouterEnfantGen(racineK, fX);
    ajouterEnfantGen(racineK, fY);
    ajouterEnfantGen(racineK, fZ);
    ajouterEnfantGen(fX, nouvNoeudGen('M'));
    ajouterEnfantGen(fX, nouvNoeudGen('N'));

    printf("  Parcours prefixe  (R -> X, Y, Z) : ");
    parcoursPrefixeGen(racineK);
    printf("\n  Parcours postfixe (R -> X, Y, Z) : ");
    parcoursPostfixeGen(racineK);
    printf("\n\n");
    libererArbreGen(&racineK);

    /* 3. Seconde transformation : Graphe quelconque par listes d'adjacence */
    printf("--- 1.3 Transformation 2 : Graphe quelconque (listes d'adjacence) ---\n");
    graphe *g = creerGraphe(5, 1);
    if (g == NULL) {
        return;
    }

    /* Graphe oriente value a 5 sommets et 8 arcs */
    ajouterArc(g, 0, 1, 5); /* Arc a : 1 -> 2, poids 5 */
    ajouterArc(g, 0, 2, 1); /* Arc b : 1 -> 3, poids 1 */
    ajouterArc(g, 2, 1, 4); /* Arc c : 3 -> 2, poids 4 */
    ajouterArc(g, 1, 3, 2); /* Arc d : 2 -> 4, poids 2 */
    ajouterArc(g, 3, 2, 1); /* Arc e : 4 -> 3, poids 1 */
    ajouterArc(g, 3, 4, 7); /* Arc f : 4 -> 5, poids 7 */
    ajouterArc(g, 4, 2, 9); /* Arc g : 5 -> 3, poids 9 */
    ajouterArc(g, 4, 3, 1); /* Arc h : 5 -> 4, poids 1 */

    afficherGraphe(g);
    printf("\n");
    libererGraphe(&g);
}



/* ============================================================================
 * QUESTION 2 : WELSH-POWELL SUR MATRICE D'ADJACENCE LINEARISEE (int *A)
 *              VALIDATION SUR LA CARTE DES 11 PAYS EUROPEENS (TD0 - Ex. 3)
 * ============================================================================
*/

static void testerQuestion2WelshPowellLinearise(void) {
    printf("======================================================================\n");
    printf("QUESTION 2 : WELSH-POWELL SUR MATRICE LINEARISEE (CARTE EUROPE)\n");
    printf("======================================================================\n\n");

    const char *nomsPays[11] = {
        "Fr", /* 0 : France     */
        "Es", /* 1 : Espagne    */
        "Po", /* 2 : Portugal   */
        "An", /* 3 : Andorre    */
        "It", /* 4 : Italie     */
        "Au", /* 5 : Autriche   */
        "Su", /* 6 : Suisse     */
        "Al", /* 7 : Allemagne  */
        "Lu", /* 8 : Luxembourg */
        "Be", /* 9 : Belgique   */
        "PB"  /* 10: Pays-Bas   */
    };

    Graph *europe = createGraph(11);
    if (europe == NULL) {
        return;
    }

    for (int i = 0; i < 11; i++) {
        setVertexLabel(europe, i, nomsPays[i]);
    }

    /* Frontieres de la France (0:Fr) : Es, An, It, Su, Al, Lu, Be */
    addEdge(europe, 0, 1);
    addEdge(europe, 0, 3);
    addEdge(europe, 0, 4);
    addEdge(europe, 0, 6);
    addEdge(europe, 0, 7);
    addEdge(europe, 0, 8);
    addEdge(europe, 0, 9);

    /* Frontieres de l'Espagne (1:Es) : Fr (deja fait), An, Po */
    addEdge(europe, 1, 2);
    addEdge(europe, 1, 3);

    /* Frontieres de l'Italie (4:It) : Fr (deja fait), Su, Au */
    addEdge(europe, 4, 5);
    addEdge(europe, 4, 6);

    /* Frontieres de l'Autriche (5:Au) : It (deja fait), Su, Al */
    addEdge(europe, 5, 6);
    addEdge(europe, 5, 7);

    /* Frontieres de la Suisse (6:Su) : Fr, It, Au (deja faits), Al */
    addEdge(europe, 6, 7);

    /* Frontieres de l'Allemagne (7:Al) : Fr, Su, Au (deja faits), Lu, Be, PB */
    addEdge(europe, 7, 8);
    addEdge(europe, 7, 9);
    addEdge(europe, 7, 10);

    /* Frontieres du Luxembourg (8:Lu) : Fr, Al (deja faits), Be */
    addEdge(europe, 8, 9);

    /* Frontieres de la Belgique (9:Be) : Fr, Lu, Al (deja faits), PB */
    addEdge(europe, 9, 10);

    displayAdjacency(europe);
    displayDegres(europe);

    printf("Execution de Welsh-Powell sur la matrice linearisee (11x11 = 121 int) :\n");
    welshPowell(europe);

    displayColoring(europe);
    printf("Verification coloration propre : %s\n\n",
           isProperColoring(europe)
               ? "VALIDE (4 couleurs = X(G))"
               : "ERREUR");

    dotExport(europe, "carte_europe.dot");
    freeGraph(europe);
}



/*
 * Point d'entree du programme permettant d'executer l'ensemble du TP3 (--tout)
 * ou de cibler individuellement la Question 1 (--q1) ou la Question 2 (--q2).
 */
int main(int argc, char *argv[]) {
    if (argc == 1 || strcmp(argv[1], "--tout") == 0) {
        testerQuestion1StructuresChainees();
        testerQuestion2WelshPowellLinearise();
        return EXIT_SUCCESS;
    }

    if (strcmp(argv[1], "--q1") == 0) {
        testerQuestion1StructuresChainees();
    } else if (strcmp(argv[1], "--q2") == 0) {
        testerQuestion2WelshPowellLinearise();
    } else {
        fprintf(stderr, "Usage : %s [--tout | --q1 | --q2]\n", argv[0]);
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
