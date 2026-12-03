#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "liste.h"
#include "arbre.h"
#include "graphe.h"


/* ============================================================================
 * Démonstration complète du TD 11 : création d'une forme polygonale, insertions,
 * suppression.
 * ============================================================================ */

static void testerPolygoneTD11(void) {
    printf("=== 1. TEST DU MODULE LISTE DOUBLEMENT CHAINEE (TD 11) ===\n");

    cellule *liste = creerSentinellePolygone();
    if (liste == NULL) {
        return;
    }

    /* Insertion des 4 sommets d'un quadrilatère */
    point p1 = {10, 20}, p2 = {35, 40}, p3 = {50, 15}, p4 = {20, 5};
    InsererCellule(0, NouvCel(p1), liste); /* Inséré après la sentinelle -> rang 1 */
    InsererCellule(1, NouvCel(p2), liste); /* Inséré après le rang 1     -> rang 2 */
    InsererCellule(2, NouvCel(p3), liste); /* Inséré après le rang 2     -> rang 3 */
    InsererCellule(3, NouvCel(p4), liste); /* Inséré après le rang 3     -> rang 4 */

    Afficher(liste);

    printf("\n-> Suppression du sommet au rang 2 (35, 40) :\n");
    SupprimeCellule(2, liste);
    Afficher(liste);

    detruirePolygone(&liste);
    printf("\n");
}



/* ============================================================================
 * Démonstration complète du TD 12 et de l'extension aux arbres génériques :
 * construction de l'arbre binaire "BRAVO", parcours et arbre k-aire.
 * ============================================================================ */

static void testerArbresTD12(void) {
    printf("=== 2. TEST DU MODULE ARBRE BINAIRE (TD 12) & ARBRE k-AIRE ===\n");

    reinitialiserCompteurArbre();

    /* Construction de l'arbre initial */
    noeud *arbre = nouvNoeud('B'); /* num = 1 */
    noeud *nA    = nouvNoeud('A'); /* num = 2 */
    noeud *nO    = nouvNoeud('O'); /* num = 3 */

    insererFG(nA, arbre, 1);
    insererFD(nO, arbre, 1);

    /* Ajout de 'R' (num = 4) en fils gauche de 'B' (num = 1) */
    noeud *nR = nouvNoeud('R');    /* num = 4 */
    insererFG(nR, arbre, 1);

    /* Ajout de 'V' (num = 5) en fils droit de 'R' (num = 4) */
    noeud *nV = nouvNoeud('V');    /* num = 5 */
    insererFD(nV, arbre, 4);

    printf("Arbre binaire du TD 12 :\n");
    printf("  Parcours prefixe  : ");
    parcoursPrefixe(arbre); /* Affiche BRAVO */
    printf("\n  Parcours infixe   : ");
    parcoursInfixe(arbre);  /* Affiche ARVBO */
    printf("\n  Parcours postfixe : ");
    parcoursPostfixe(arbre); /* Affiche AVROB */
    printf("\n  Notation triplet  : ");
    afficherTermeParenth(arbre);
    printf("\n\n");

    libererArbreBinaire(&arbre);

    /* Test de l'extension à un arbre générique k-aire (racine R avec 3 enfants) */
    noeudGen *racineGen = nouvNoeudGen('R');
    noeudGen *e1 = nouvNoeudGen('X');
    noeudGen *e2 = nouvNoeudGen('Y');
    noeudGen *e3 = nouvNoeudGen('Z');
    ajouterEnfantGen(racineGen, e1);
    ajouterEnfantGen(racineGen, e2);
    ajouterEnfantGen(racineGen, e3);
    ajouterEnfantGen(e1, nouvNoeudGen('M'));
    ajouterEnfantGen(e1, nouvNoeudGen('N'));

    printf("Extension Arbre Generique k-aire :\n");
    printf("  Parcours prefixe  : ");
    parcoursPrefixeGen(racineGen);
    printf("\n  Parcours postfixe : ");
    parcoursPostfixeGen(racineGen);
    printf("\n\n");

    libererArbreGen(&racineGen);
}



/* ============================================================================
 * Démonstration complète de l'extension aux graphes quelconques sur le graphe
 * exact du cours d'Algorithmique Avancée 2 (5 sommets, 8 arcs).
 * ============================================================================ */

static void testerGrapheQuelconque(void) {
    printf("=== 3. TEST DE L'EXTENSION AU GRAPHE QUELCONQUE ===\n");

    graphe *g = creerGraphe(5, 1);
    if (g == NULL) {
        return;
    }

    /* Insertion des 8 arcs pondérés du tableau de la slide 5 (Algo Avancée 2) */
    ajouterArc(g, 0, 1, 5); /* Arc a : 1 -> 2, poids 5 */
    ajouterArc(g, 0, 2, 1); /* Arc b : 1 -> 3, poids 1 */
    ajouterArc(g, 2, 1, 4); /* Arc c : 3 -> 2, poids 4 */
    ajouterArc(g, 1, 3, 2); /* Arc d : 2 -> 4, poids 2 */
    ajouterArc(g, 3, 2, 1); /* Arc e : 4 -> 3, poids 1 */
    ajouterArc(g, 3, 4, 7); /* Arc f : 4 -> 5, poids 7 */
    ajouterArc(g, 4, 2, 9); /* Arc g : 5 -> 3, poids 9 */
    ajouterArc(g, 4, 3, 1); /* Arc h : 5 -> 4, poids 1 */

    afficherGraphe(g);

    printf("\n-> Suppression de l'arc (4 -> 3) :\n");
    supprimerArc(g, 3, 2);
    afficherGraphe(g);

    libererGraphe(&g);
}



/*
 * Point d'entrée du programme utilisant argc et argv pour permettre de cibler
 * un module particulier en ligne de commande ou de tout exécuter par défaut.
 */
int main(int argc, char *argv[]) {
    if (argc == 1 || strcmp(argv[1], "--tout") == 0) {
        testerPolygoneTD11();
        testerArbresTD12();
        testerGrapheQuelconque();
        return EXIT_SUCCESS;
    }

    if (strcmp(argv[1], "--liste") == 0) {
        testerPolygoneTD11();
    } else if (strcmp(argv[1], "--arbre") == 0) {
        testerArbresTD12();
    } else if (strcmp(argv[1], "--graphe") == 0) {
        testerGrapheQuelconque();
    } else {
        fprintf(stderr, "Usage : %s [--tout | --liste | --arbre | --graphe]\n", argv[0]);
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
