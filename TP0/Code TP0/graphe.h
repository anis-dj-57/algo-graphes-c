#ifndef GRAPHE_H
#define GRAPHE_H

#include <stdio.h>
#include <stdlib.h>

/*
 * Extension finale demandée à la Partie B du TP0 : représenter un graphe quelconque.
 * En s'appuyant sur la slide 8 d'Algorithmique Avancée 2 ("Listes chaînées et
 * files d'attente"), chaque sommet possède deux listes doublement chaînées :
 *   - la liste de ses successeurs (arcs sortants),
 *   - la liste de ses prédécesseurs (arcs entrants).
 *
 * Chaque maillon "arcAdj" représente une connexion vers un sommet "voisin" avec
 * un "poids" (pour supporter les graphes valués de la slide 5 d'Algo Avancée 2).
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
    int estOriente;   /* 1 si graphe orienté, 0 si non orienté */
    sommet *noeuds;   /* Tableau dynamique des sommets */
} graphe;

graphe *creerGraphe(int nbSommets, int estOriente);
void ajouterArc(graphe *g, int src, int dest, int poids);
void supprimerArc(graphe *g, int src, int dest);
void afficherGraphe(graphe *g);
void libererGraphe(graphe **g);

#endif /* GRAPHE_H */
