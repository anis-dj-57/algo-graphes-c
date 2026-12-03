#ifndef GRAPH_H
#define GRAPH_H

#include <stdio.h>
#include <stdlib.h>

/*
 * Structure "Graph" refondue pour la Question 2 du TP3 :
 * Au lieu d'un tableau de pointeurs "int **A" , la matrice d'adjacence est
 * desormais representee par un unique tableau 1D contigu "int *A" de taille n * n.
 *
 * Conformement a la slide 11 du cours d'Algorithmique Avancee 1 :
 *   int *adj = (int *)malloc(sizeof(int) * (ordre * ordre));
 *   adj[u * ordre + v] = value;
 */
struct Graph {
    int n;                /* Nombre de sommets (ordre du graphe) */
    int *A;               /* Matrice d'adjacence linearisee 1D (n * n cases) */
    int *colors;          /* Tableau des couleurs attribuees aux sommets */
    int *degrees;         /* Tableau des degres des sommets */
    const char **labels;  /* Etiquettes textuelles optionnelles des sommets */
};

typedef struct Graph Graph;

/* Prototypes de gestion de la matrice linearisee et de Welsh-Powell */
Graph *createGraph(int n);
void setVertexLabel(Graph *g, int u, const char *label);
void addEdge(Graph *g, int u, int v);
int getEdgeLin(const Graph *g, int u, int v);
int neighborUsingColor(Graph *g, int vertex, int color);
void welshPowell(Graph *g);
int isProperColoring(Graph *g);
void displayAdjacency(Graph *g);
void displayDegres(Graph *g);
void displayColoring(Graph *g);
void dotExport(Graph *g, const char *fileName);
void freeGraph(Graph *g);

#endif /* GRAPH_H */
