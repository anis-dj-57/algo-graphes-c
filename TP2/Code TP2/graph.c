#include "graph.h"


/* ============================================================================
 * FONCTIONS INTERNES PRIVÉES (static)
 * ============================================================================ */


/*
 * Duplique une chaîne de caractères en allouant dynamiquement la mémoire
 * nécessaire. Remplace strdup() qui n'appartient pas au standard strict C99.
 */
static char *duplicateString(const char *src) {
    if (src == NULL) {
        return NULL;
    }

    size_t len = strlen(src) + 1;
    char *copy = (char *)malloc(len * sizeof(char));
    if (copy != NULL) {
        memcpy(copy, src, len);
    }
    return copy;
}



/*
 * Parcourt chaque ligne "i" de la matrice d'adjacence afin de garantir que
 * "g->degrees[i]" reflète exactement le nombre de voisins de "i" en O(n^2).
 */
static void computeDegrees(Graph *g) {
    if (g == NULL) {
        return;
    }

    for (int i = 0; i < g->n; i++) {
        int deg = 0;
        for (int j = 0; j < g->n; j++) {
            if (g->A[i][j] != 0) {
                deg++;
            }
        }
        g->degrees[i] = deg;
    }
}



/*
 * Réalise l'Étape 1 de l'algorithme de Welsh-Powell :
 * "1. Trier la liste des sommets par ordre décroissant de degrés".
 * Utilise un tri par dénombrement en O(n)
 */
static void sortVerticesByDegree(const Graph *g, int *verticesOrder) {
    if (g == NULL || verticesOrder == NULL || g->n <= 0) {
        return;
    }

    int *count = (int *)calloc((size_t)g->n, sizeof(int));
    int *startPos = (int *)calloc((size_t)g->n, sizeof(int));

    if (count == NULL || startPos == NULL) {
        /* Repli sécurisé par sélection en O(n^2) si la mémoire auxiliaire manque */
        free(count);
        free(startPos);
        for (int i = 0; i < g->n; i++) {
            verticesOrder[i] = i;
        }
        for (int i = 0; i < g->n - 1; i++) {
            int maxIdx = i;
            for (int j = i + 1; j < g->n; j++) {
                if (g->degrees[verticesOrder[j]] > g->degrees[verticesOrder[maxIdx]]) {
                    maxIdx = j;
                }
            }
            int tmp = verticesOrder[i];
            verticesOrder[i] = verticesOrder[maxIdx];
            verticesOrder[maxIdx] = tmp;
        }
        return;
    }

    /* Étape 1 : count[d] dénombre combien de sommets possèdent le degré d */
    for (int u = 0; u < g->n; u++) {
        int d = g->degrees[u];
        if (d < 0) {
            d = 0;
        } else if (d >= g->n) {
            d = g->n - 1;
        }
        count[d]++;
    }

    /* Étape 2 : startPos[d] indique l'indice de départ des sommets de degré d */
    int cumul = 0;
    for (int d = g->n - 1; d >= 0; d--) {
        startPos[d] = cumul;
        cumul += count[d];
    }

    /* Étape 3 : Placement direct en O(n) avec conservation de l'ordre des indices */
    for (int u = 0; u < g->n; u++) {
        int d = g->degrees[u];
        if (d < 0) {
            d = 0;
        } else if (d >= g->n) {
            d = g->n - 1;
        }
        verticesOrder[startPos[d]] = u;
        startPos[d]++;
    }

    free(count);
    free(startPos);
}



/*
 * Moteur interne factorisé de l'algorithme de Welsh-Powell.
 * Si "verbose" vaut 1, affiche la trace détaillée d'attribution des couleurs ;
 * si "verbose" vaut 0 (utilisé lors des simulations de la Question 3), exécute
 * uniquement l'algorithme pour mesurer le temps CPU pur sans coût d'E/S.
 */
static void runWelshPowellCore(Graph *g, int verbose) {
    if (g == NULL || g->n <= 0) {
        return;
    }

    /* 1. Calcul des degrés en O(n^2) et réinitialisation des couleurs en O(n) */
    computeDegrees(g);
    for (int i = 0; i < g->n; i++) {
        g->colors[i] = -1;
    }

    /* 2. Tri des sommets par degrés décroissants en O(n) */
    int *verticesOrder = (int *)malloc((size_t)g->n * sizeof(int));
    if (verticesOrder == NULL) {
        fprintf(stderr, "Erreur : echec d'allocation pour verticesOrder.\n");
        return;
    }
    sortVerticesByDegree(g, verticesOrder);

    int c = 0; /* Identifiant de la couleur courante */

    /* 3. Parcours glouton de la liste triée */
    for (int i = 0; i < g->n; i++) {
        int u = verticesOrder[i];

        if (g->colors[u] == -1) {
            g->colors[u] = c;
            if (verbose) {
                printf("Vertex %d (%s): color %d\n", u, getVertexLabel(g, u), c);
            }

            /*
             * Propagation de la couleur "c" aux sommets suivants non colorés
             * et non adjacents à un sommet possédant déjà la couleur "c".
             */
            for (int j = i + 1; j < g->n; j++) {
                int v = verticesOrder[j];

                if (g->colors[v] == -1 && !neighborUsingColor(g, v, c)) {
                    g->colors[v] = c;
                    if (verbose) {
                        printf("Vertex %d (%s): color %d\n", v, getVertexLabel(g, v), c);
                    }
                }
            }

            c++;
            if (verbose) {
                printf("\n");
            }
        }
    }

    free(verticesOrder);
}


/* ============================================================================
 * FONCTIONS PUBLIQUES
 * ============================================================================ */


/*
 * Alloue et initialise un graphe d'ordre "n" représenté par sa matrice
 * d'adjacence dynamique ainsi que son tableau d'étiquettes (TP2).
 */
Graph *createGraph(int n) {
    if (n <= 0) {
        fprintf(stderr, "Erreur : l'ordre du graphe doit etre strictement positif.\n");
        return NULL;
    }

    Graph *g = (Graph *)malloc(sizeof(Graph));
    if (g == NULL) {
        fprintf(stderr, "Erreur fatale : echec d'allocation pour la structure Graph.\n");
        return NULL;
    }
    g->n = n;

    g->A = (int **)malloc(n * sizeof(int *));
    g->colors = (int *)malloc(n * sizeof(int));
    g->degrees = (int *)malloc(n * sizeof(int));
    g->labels = (char **)calloc(n, sizeof(char *));

    if (g->A == NULL || g->colors == NULL || g->degrees == NULL || g->labels == NULL) {
        fprintf(stderr, "Erreur fatale : echec d'allocation des tableaux du graphe.\n");
        free(g->A);
        free(g->colors);
        free(g->degrees);
        free(g->labels);
        free(g);
        return NULL;
    }

    for (int i = 0; i < n; i++) {
        g->A[i] = (int *)calloc(n, sizeof(int));
        if (g->A[i] == NULL) {
            for (int k = 0; k < i; k++) {
                free(g->A[k]);
                free(g->labels[k]);
            }
            free(g->A);
            free(g->colors);
            free(g->degrees);
            free(g->labels);
            free(g);
            return NULL;
        }
        g->colors[i] = -1;
        g->degrees[i] = 0;

        /* Étiquette par défaut : numéro du sommet converti en chaîne */
        char defaultLabel[16];
        snprintf(defaultLabel, sizeof(defaultLabel), "%d", i);
        g->labels[i] = duplicateString(defaultLabel);
    }

    return g;
}



/*
 * Attribue ou remplace l'étiquette textuelle associée au sommet "u".
 */
void setVertexLabel(Graph *g, int u, const char *label) {
    if (g == NULL || u < 0 || u >= g->n || label == NULL) {
        return;
    }

    char *newLabel = duplicateString(label);
    if (newLabel != NULL) {
        free(g->labels[u]);
        g->labels[u] = newLabel;
    }
}



/*
 * Retourne l'étiquette textuelle associée au sommet "u".
 */
const char *getVertexLabel(const Graph *g, int u) {
    if (g == NULL || g->labels == NULL || u < 0 || u >= g->n || g->labels[u] == NULL) {
        return "?";
    }
    return g->labels[u];
}



/*
 * Ajoute une arête non orientée entre les sommets "u" et "v" dans un graphe simple.
 */
void addEdge(Graph *g, int u, int v) {
    if (g == NULL || u < 0 || u >= g->n || v < 0 || v >= g->n || u == v) {
        return;
    }

    if (g->A[u][v] == 0) {
        g->A[u][v] = 1;
        g->A[v][u] = 1;
        g->degrees[u]++;
        g->degrees[v]++;
    }
}



/*
 * Vérifie en O(n) si le sommet "vertex" possède au moins un voisin adjacent
 * ayant déjà reçu la couleur "color".
 */
int neighborUsingColor(Graph *g, int vertex, int color) {
    if (g == NULL || vertex < 0 || vertex >= g->n) {
        return 0;
    }

    for (int i = 0; i < g->n; i++) {
        if (g->A[vertex][i] == 1 && g->colors[i] == color) {
            return 1;
        }
    }
    return 0;
}



/*
 * Exécution standard (verbeuse) de l'algorithme de Welsh-Powell.
 */
void welshPowell(Graph *g) {
    runWelshPowellCore(g, 1);
}



/*
 * Exécution silencieuse de l'algorithme de Welsh-Powell pour les mesures
 * empiriques de temps d'exécution (Question 3 du TP2).
 */
void welshPowellSilent(Graph *g) {
    runWelshPowellCore(g, 0);
}



/*
 * Vérifie si la coloration obtenue est une coloration propre
 */
int isProperColoring(Graph *g) {
    if (g == NULL) {
        return 0;
    }

    for (int u = 0; u < g->n; u++) {
        if (g->colors[u] < 0) {
            return 0;
        }
        for (int v = u + 1; v < g->n; v++) {
            if (g->A[u][v] == 1 && g->colors[u] == g->colors[v]) {
                return 0;
            }
        }
    }
    return 1;
}



/*
 * Affiche la matrice d'adjacence complète du graphe avec les étiquettes.
 */
void displayAdjacency(Graph *g) {
    if (g == NULL) {
        return;
    }

    printf("adjacency matrix:\n");
    printf("      ");
    for (int i = 0; i < g->n; i++) {
        printf("%-3s ", getVertexLabel(g, i));
    }
    printf("\n");

    for (int i = 0; i < g->n; i++) {
        printf("%2d %-2s: ", i, getVertexLabel(g, i));
        for (int j = 0; j < g->n; j++) {
            printf(" %d  ", g->A[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}



/*
 * Affiche le degré de chaque sommet avec son étiquette.
 */
void displayDegres(Graph *g) {
    if (g == NULL) {
        return;
    }

    computeDegrees(g);
    printf("Vertices degrees:\n");
    for (int i = 0; i < g->n; i++) {
        printf("Vertex %2d (%-2s): degree=%d\n", i, getVertexLabel(g, i), g->degrees[i]);
    }
    printf("\n");
}



/*
 * Affiche le nombre total de couleurs utilisées ainsi que la partition des
 * sommets (numéro et étiquette) par couleur.
 */
void displayColoring(Graph *g) {
    if (g == NULL) {
        return;
    }

    printf("Coloring:\n");

    int nbColors = 0;
    for (int i = 0; i < g->n; i++) {
        if (g->colors[i] >= nbColors) {
            nbColors = g->colors[i] + 1;
        }
    }

    printf("Number of colors: %d\n\n", nbColors);

    for (int c = 0; c < nbColors; c++) {
        printf("Color %d: ", c);
        for (int i = 0; i < g->n; i++) {
            if (g->colors[i] == c) {
                printf("%s(%d) ", getVertexLabel(g, i), i);
            }
        }
        printf("\n");
    }
}



/*
 * Exporte le graphe coloré au format DOT (Graphviz) en incluant l'étiquette
 * de chaque sommet ainsi que sa couleur attribuée.
 */
void dotExport(Graph *g, const char *fileName) {
    if (g == NULL || fileName == NULL) {
        return;
    }

    FILE *f = fopen(fileName, "w");
    if (!f) {
        perror("Error creating dot file");
        return;
    }

    fprintf(f, "graph G {\n");
    fprintf(f, "    node [style=filled, fontname=\"Helvetica\"];\n");

    const char *colorsPalette[] = {
        "red", "blue", "green", "yellow",
        "pink", "cyan", "violet", "gold", "coral", "lime"
    };
    int nbColorsPalette = 10;

    for (int i = 0; i < g->n; i++) {
        int c = g->colors[i];
        const char *htmlColor = (c >= 0) ? colorsPalette[c % nbColorsPalette] : "white";
        fprintf(f, "    %d [fillcolor=%s, label=\"%s\\n(id:%d, c%d)\"];\n",
                i, htmlColor, getVertexLabel(g, i), i, c);
    }

    /* Écriture des arêtes du graphe non orienté (triangle supérieur j > i) */
    for (int i = 0; i < g->n; i++) {
        for (int j = i + 1; j < g->n; j++) {
            if (g->A[i][j] == 1) {
                fprintf(f, "    %d -- %d;\n", i, j);
            }
        }
    }

    fprintf(f, "}\n");
    fclose(f);
    printf("\n==> DOT file written: %s\n", fileName);
    printf("    Visualize: dot -Tpng %s -o %s.png\n\n", fileName, fileName);
}



/*
 * Libère proprement chaque ligne de la matrice d'adjacence, chaque chaîne du
 * tableau d'étiquettes, les tableaux dynamiques et la structure englobante.
 */
void freeGraph(Graph *g) {
    if (g == NULL) {
        return;
    }

    for (int i = 0; i < g->n; i++) {
        free(g->A[i]);
        if (g->labels != NULL) {
            free(g->labels[i]);
        }
    }
    free(g->A);
    free(g->colors);
    free(g->degrees);
    free(g->labels);
    free(g);
}
