#ifndef GRAPH_H
#define GRAPH_H

#include <stdio.h>
#include <stdlib.h>

/*
 * Structure "Graph" fournie par l'énoncé.
 */
struct Graph {
    int n;          /* Nombre de sommets (ordre du graphe) */
    int **A;        /* Matrice d'adjacence dynamique (n x n) */
    int *colors;    /* Tableau des couleurs attribuées aux sommets */
    int *degrees;   /* Tableau des degrés des sommets */
};

typedef struct Graph Graph;

/* Prototypes imposés */
Graph *createGraph(int n);
int neighborUsingColor(Graph *g, int vertex, int color);
void welshPowell(Graph *g);
void displayAdjacency(Graph *g);
void displayDegres(Graph *g);
void displayColoring(Graph *g);
void dotExport(Graph *g, const char *fileName);
void freeGraph(Graph *g);

/*
 * Primitives complémentaires pour la construction symétrique d'un graphe simple
 * non orienté et la vérification de la coloration propre obtenue.
 */
void addEdge(Graph *g, int u, int v);
int isProperColoring(Graph *g);

#endif /* GRAPH_H */
