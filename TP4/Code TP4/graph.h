#ifndef GRAPH_H
#define GRAPH_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Structure "Graph" */
struct Graph {
    int n;          /* Nombre de sommets (ordre N du graphe) */
    int **A;        /* Matrice d'adjacence dynamique (N x N) */
    int *colors;    /* Tableau des couleurs attribuées aux sommets */
    int *degrees;   /* Tableau des degrés des sommets */
};

typedef struct Graph Graph;

/* Prototypes de base */
Graph *createGraph(int n);
int neighborUsingColor(Graph *g, int vertex, int color);
void welshPowell(Graph *g);
void displayAdjacency(Graph *g);
void displayDegres(Graph *g);
void displayColoring(Graph *g);
void dotExport(Graph *g, char *fileName);
void freeGraph(Graph *g);

/* Primitives de construction et de vérification de coloration propre */
void addEdge(Graph *g, int u, int v);
int isProperColoring(Graph *g);
int countUsedColors(Graph *g);

/*
 * Primitives spécifiques au TP4 :
 *   1. Exécution silencieuse instrumentée de Welsh-Powell retournant le nombre
 *      d'opérations élémentaires (IC) pour l'étude multi-échelle N = 10..10000.
 *   2. Génération de graphes aléatoires selon le modèle d'Erdős-Rényi G(N, p).
 *   3. Calcul exact de la complexité spatiale.
 */
unsigned long long welshPowellSilent(Graph *g);
void generateRandomGraphErdosRenyi(Graph *g, double probability);
unsigned long long computeGraphMemoryCells(int n);
unsigned long long computeGraphMemoryBytes(int n);

#endif /* GRAPH_H */
