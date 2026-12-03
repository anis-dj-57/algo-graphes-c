#ifndef GRAPHNIMP_H
#define GRAPHNIMP_H

#include <stdio.h>
#include <stdlib.h>

/*
 * Transformation pour representer un graphe quelconque (TP3 - Question 1).
 * Contrairement a un arbre ou chaque sommet possede un unique parent, un sommet
 * de graphe peut appartenir aux listes de voisinage d'un nombre arbitraire de
 * sommets et former des cycles. On dissocie donc les sommets (stockes dans le
 * tableau dynamique "noeuds") des maillons d'adjacence "arcAdj".
 *
 * En s'appuyant sur la slide 8 d'Algorithmique Avancee 2 ("Listes chainees et
 * files d'attente"), chaque sommet possede deux listes doublement chainees :
 *   - la liste de ses successeurs (arcs sortants),
 *   - la liste de ses predecesseurs (arcs entrants).
 */
typedef struct arcAdj {
    int voisin;
    int poids;
    struct arcAdj *suiv;
    struct arcAdj *prec;
} arcAdj;

typedef struct sommet {
    int id;
    arcAdj *successeurs;
    arcAdj *predecesseurs;
} sommet;

typedef struct graphe {
    int nbSommets;    /* Ordre du graphe |V| */
    int nbAretes;     /* Taille du graphe |E| */
    int estOriente;   /* 1 si graphe oriente, 0 si non oriente */
    sommet *noeuds;   /* Tableau dynamique des sommets */
} graphe;

graphe *creerGraphe(int nbSommets, int estOriente);
void ajouterArc(graphe *g, int src, int dest, int poids);
void supprimerArc(graphe *g, int src, int dest);
void afficherGraphe(graphe *g);
void libererGraphe(graphe **g);

#endif /* GRAPHNIMP_H */
