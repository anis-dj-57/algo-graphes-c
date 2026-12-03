#ifndef GRAPH_H
#define GRAPH_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * Structure "Graph" issue du TP1 et enrichie pour le TP2 (Question 1) :
 * ajout du tableau dynamique d'étiquettes "labels" permettant d'associer
 * un nom explicite (ex: "Fr", "Es", ...) à chaque sommet.
 */
struct Graph {
    int n;          /* Nombre de sommets (ordre du graphe) */
    int **A;        /* Matrice d'adjacence dynamique (n x n) */
    int *colors;    /* Tableau des couleurs attribuées aux sommets */
    int *degrees;   /* Tableau des degrés des sommets */
    char **labels;  /* Tableau dynamique des étiquettes des sommets (TP2) */
};

typedef struct Graph Graph;

/* Prototypes de base (issus du TP1) */
Graph *createGraph(int n);
int neighborUsingColor(Graph *g, int vertex, int color);
void welshPowell(Graph *g);
void displayAdjacency(Graph *g);
void displayDegres(Graph *g);
void displayColoring(Graph *g);
void dotExport(Graph *g, const char *fileName);
void freeGraph(Graph *g);

/* Primitives de construction et de validation (issues du TP1) */
void addEdge(Graph *g, int u, int v);
int isProperColoring(Graph *g);

/* Nouvelles primitives du TP2 : gestion des étiquettes et mode silencieux (benchmark) */
void setVertexLabel(Graph *g, int u, const char *label);
const char *getVertexLabel(const Graph *g, int u);
void welshPowellSilent(Graph *g);

#endif /* GRAPH_H */
