#include "graph.h"


/* ============================================================================
 * FONCTIONS INTERNES PRIVEES (static)
 * ============================================================================ */


/*
 * Traduit un couple de coordonnees matricielles 2D (u, v) en son indice unique
 * au sein du ruban contigu 1D de taille n^2 :
 *     indice = u * n + v
 */
static int offsetLin(int n, int u, int v) {
    return u * n + v;
}



/*
 * Calcule le degre de chaque sommet "i" en sommant les entrees non nulles de sa
 * ligne dans la matrice linearisee (k_i = somme sur j de A[i * n + j]).
 *
 * Optimisation liee a la linearisation :
 * Au lieu de recalculer la multiplication "i * g->n + j" a chaque tour de la
 * boucle interne, on positionne un pointeur "ligneCourante" directement au debut
 * de la tranche contigue de la ligne "i" :
 *     const int *ligneCourante = g->A + (i * g->n);
 * Le balayage de "ligneCourante[j]" exploite alors pleinement la localite
 * spatiale du cache processeur.
 */
static void computeDegrees(Graph *g) {
    if (g == NULL || g->A == NULL) {
        return;
    }

    for (int i = 0; i < g->n; i++) {
        const int *ligneCourante = g->A + (i * g->n);
        int deg = 0;
        for (int j = 0; j < g->n; j++) {
            if (ligneCourante[j] != 0) {
                deg++;
            }
        }
        g->degrees[i] = deg;
    }
}



/*
 * Etape 1 de l'algorithme de Welsh-Powell : trier les sommets par ordre
 * decroissant de leurs degres.
 */
static void sortVerticesByDegree(const Graph *g, int *verticesOrder) {
    if (g == NULL || verticesOrder == NULL || g->n <= 0) {
        return;
    }

    int *count = (int *)calloc(g->n, sizeof(int));
    int *startPos = (int *)calloc(g->n, sizeof(int));

    if (count == NULL || startPos == NULL) {
        /* Repli securise par selection si l'allocation auxiliaire echoue */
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

    /* 1. Comptage du nombre de sommets pour chaque valeur de degre d */
    for (int u = 0; u < g->n; u++) {
        int d = g->degrees[u];
        if (d < 0) {
            d = 0;
        } else if (d >= g->n) {
            d = g->n - 1;
        }
        count[d]++;
    }

    /* 2. Cumul des positions de depart en parcourant les degres a rebours (n-1 -> 0) */
    int cumul = 0;
    for (int d = g->n - 1; d >= 0; d--) {
        startPos[d] = cumul;
        cumul += count[d];
    }

    /* 3. Placement direct de chaque sommet u dans sa tranche de degre */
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


/* ============================================================================
 * FONCTIONS PUBLIQUES
 * ============================================================================ */


/*
 * Alloue et initialise un graphe d'ordre "n" muni d'une matrice d'adjacence
 * linearisee 1D de n * n entiers.
 *
 * Avantage majeur par rapport au TP1 :
 * Au lieu d'effectuer 1 + n appels a malloc/calloc (un pour "int **A" puis un
 * par ligne "g->A[i]"), une seule allocation contigue de n^2 entiers suffit.
 * Cela elimine le surcout memoire des n pointeurs intermediaires et simplifie
 * radicalement la gestion des erreurs d'allocation.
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

    /* Allocation unique du bloc linearise de n * n cases initialisees a 0 */
    g->A = (int *)calloc(n * n, sizeof(int));
    g->colors = (int *)malloc(n * sizeof(int));
    g->degrees = (int *)calloc(n, sizeof(int));
    g->labels = (const char **)calloc(n, sizeof(const char *));

    if (g->A == NULL || g->colors == NULL || g->degrees == NULL || g->labels == NULL) {
        fprintf(stderr, "Erreur fatale : echec d'allocation des tableaux du graphe.\n");
        free(g->A);
        free(g->colors);
        free(g->degrees);
        free((void *)g->labels);
        free(g);
        return NULL;
    }

    for (int i = 0; i < n; i++) {
        g->colors[i] = -1;
    }

    return g;
}



/*
 * Associe une etiquette textuelle (ex: "Fr", "Es") au sommet d'indice "u".
 */
void setVertexLabel(Graph *g, int u, const char *label) {
    if (g == NULL || u < 0 || u >= g->n) {
        return;
    }
    g->labels[u] = label;
}



/*
 * Ajoute une arete non orientee entre "u" et "v" dans la matrice linearisee.
 */
void addEdge(Graph *g, int u, int v) {
    if (g == NULL || g->A == NULL || u < 0 || u >= g->n || v < 0 || v >= g->n || u == v) {
        return;
    }

    int idxUV = offsetLin(g->n, u, v);
    int idxVU = offsetLin(g->n, v, u);

    if (g->A[idxUV] == 0) {
        g->A[idxUV] = 1;
        g->A[idxVU] = 1;
        g->degrees[u]++;
        g->degrees[v]++;
    }
}



/*
 * Consulte en temps constant O(1) l'existence d'une arete entre "u" et "v"
 * via la formule d'adressage linearise u * n + v.
 */
int getEdgeLin(const Graph *g, int u, int v) {
    if (g == NULL || g->A == NULL || u < 0 || u >= g->n || v < 0 || v >= g->n) {
        return 0;
    }
    return g->A[offsetLin(g->n, u, v)];
}



/*
 * Teste si le sommet "vertex" possede au moins un voisin ayant deja recu la
 * couleur "color".
 * Grace a la linearisation, on pointe directement sur le debut de la tranche
 * memoire de "vertex" (g->A + vertex * g->n) et on inspecte ses n colonnes.
 */
int neighborUsingColor(Graph *g, int vertex, int color) {
    if (g == NULL || g->A == NULL || vertex < 0 || vertex >= g->n) {
        return 0;
    }

    const int *row = g->A + (vertex * g->n);
    for (int i = 0; i < g->n; i++) {
        if (row[i] == 1 && g->colors[i] == color) {
            return 1;
        }
    }
    return 0;
}



/*
 * Algorithme de coloration gloutonne de Welsh et Powell operant sur la matrice
 * d'adjacence linearisee.
 */
void welshPowell(Graph *g) {
    if (g == NULL || g->A == NULL || g->n <= 0) {
        return;
    }

    /* 1. Mise a jour des degres et remise a l'etat non colore (-1) */
    computeDegrees(g);
    for (int i = 0; i < g->n; i++) {
        g->colors[i] = -1;
    }

    /* 2. Construction de l'ordre de parcours par degres decroissants */
    int *verticesOrder = (int *)malloc((size_t)g->n * sizeof(int));
    if (verticesOrder == NULL) {
        fprintf(stderr, "Erreur : echec d'allocation pour verticesOrder.\n");
        return;
    }
    sortVerticesByDegree(g, verticesOrder);

    int c = 0;

    /* 3. Attribution et propagation gloutonne couleur par couleur */
    for (int i = 0; i < g->n; i++) {
        int u = verticesOrder[i];

        if (g->colors[u] == -1) {
            g->colors[u] = c;
            if (g->labels[u] != NULL) {
                printf("Vertex %2d (%s) : color %d\n", u, g->labels[u], c);
            } else {
                printf("Vertex %2d : color %d\n", u, c);
            }

            for (int j = i + 1; j < g->n; j++) {
                int v = verticesOrder[j];

                if (g->colors[v] == -1 && !neighborUsingColor(g, v, c)) {
                    g->colors[v] = c;
                    if (g->labels[v] != NULL) {
                        printf("Vertex %2d (%s) : color %d\n", v, g->labels[v], c);
                    } else {
                        printf("Vertex %2d : color %d\n", v, c);
                    }
                }
            }

            c++;
            printf("\n");
        }
    }

    free(verticesOrder);
}



/*
 * Verifie que la coloration produite est propre :
 * aucun couple de sommets adjacents (g->A[u * n + v] == 1) ne doit partager
 * la meme couleur.
 */
int isProperColoring(Graph *g) {
    if (g == NULL || g->A == NULL) {
        return 0;
    }

    for (int u = 0; u < g->n; u++) {
        if (g->colors[u] < 0) {
            return 0;
        }
        const int *rowU = g->A + (u * g->n);
        for (int v = u + 1; v < g->n; v++) {
            if (rowU[v] == 1 && g->colors[u] == g->colors[v]) {
                return 0;
            }
        }
    }
    return 1;
}



/*
 * Affiche la matrice d'adjacence linearisee sous forme tabulaire 2D en lisant
 * chaque case a l'indice [i * n + j].
 */
void displayAdjacency(Graph *g) {
    if (g == NULL || g->A == NULL) {
        return;
    }

    printf("Matrice d'adjacence linearisee (int *A de %d = %dx%d cases) :\n",
           g->n * g->n, g->n, g->n);
    printf("       ");
    for (int j = 0; j < g->n; j++) {
        if (g->labels[j] != NULL) {
            printf("%3s", g->labels[j]);
        } else {
            printf("%3d", j);
        }
    }
    printf("\n");

    for (int i = 0; i < g->n; i++) {
        if (g->labels[i] != NULL) {
            printf("%2d(%2s):", i, g->labels[i]);
        } else {
            printf("%5d :", i);
        }

        const int *row = g->A + (i * g->n);
        for (int j = 0; j < g->n; j++) {
            printf("%3d", row[j]);
        }
        printf("\n");
    }
    printf("\n");
}



/*
 * Affiche le degre de chaque sommet calcule sur la matrice linearisee.
 */
void displayDegres(Graph *g) {
    if (g == NULL) {
        return;
    }

    computeDegrees(g);
    printf("Degres des sommets :\n");
    for (int i = 0; i < g->n; i++) {
        if (g->labels[i] != NULL) {
            printf("  Vertex %2d (%2s) : degree = %d\n", i, g->labels[i], g->degrees[i]);
        } else {
            printf("  Vertex %2d : degree = %d\n", i, g->degrees[i]);
        }
    }
    printf("\n");
}



/*
 * Affiche le bilan de la coloration et regroupe les sommets par classe de couleur.
 */
void displayColoring(Graph *g) {
    if (g == NULL) {
        return;
    }

    int nbColors = 0;
    for (int i = 0; i < g->n; i++) {
        if (g->colors[i] >= nbColors) {
            nbColors = g->colors[i] + 1;
        }
    }

    printf("Resultat de la coloration :\n");
    printf("Nombre total de couleurs utilisees : %d\n\n", nbColors);

    for (int c = 0; c < nbColors; c++) {
        printf("  Couleur %d : ", c);
        for (int i = 0; i < g->n; i++) {
            if (g->colors[i] == c) {
                if (g->labels[i] != NULL) {
                    printf("%s(%d) ", g->labels[i], i);
                } else {
                    printf("%d ", i);
                }
            }
        }
        printf("\n");
    }
    printf("\n");
}



/*
 * Exporte le graphe colore au format DOT (Graphviz) en parcourant le triangle
 * superieur strict (j > i) du ruban linearise via l'offset i * n + j.
 */
void dotExport(Graph *g, const char *fileName) {
    if (g == NULL || g->A == NULL || fileName == NULL) {
        return;
    }

    FILE *f = fopen(fileName, "w");
    if (f == NULL) {
        perror("Erreur lors de la creation du fichier DOT");
        return;
    }

    fprintf(f, "graph G {\n");
    fprintf(f, "    node [style=filled, fontname=\"Helvetica\"];\n");

    const char *colorsPalette[] = {
        "salmon", "lightskyblue", "palegreen", "khaki",
        "plum", "cyan", "violet", "gold", "coral", "lime"
    };
    int nbColorsPalette = 10;

    for (int i = 0; i < g->n; i++) {
        int c = g->colors[i];
        const char *fillColor = (c >= 0) ? colorsPalette[c % nbColorsPalette] : "white";
        if (g->labels[i] != NULL) {
            fprintf(f, "    %d [fillcolor=%s, label=\"%s\\n(id:%d, c%d)\"];\n",
                    i, fillColor, g->labels[i], i, c);
        } else {
            fprintf(f, "    %d [fillcolor=%s, label=\"%d\\n(c%d)\"];\n",
                    i, fillColor, i, c);
        }
    }

    for (int i = 0; i < g->n; i++) {
        const int *row = g->A + (i * g->n);
        for (int j = i + 1; j < g->n; j++) {
            if (row[j] == 1) {
                fprintf(f, "    %d -- %d;\n", i, j);
            }
        }
    }

    fprintf(f, "}\n");
    fclose(f);
    printf("==> Fichier DOT genere : %s\n", fileName);
    printf("    Commande Graphviz  : dot -Tpng %s -o %s.png\n\n", fileName, fileName);
}



/*
 * Libere la structure Graph.
 * Grace a la linearisation de la matrice d'adjacence, un unique appel a
 * free(g->A) restitue l'integralite des n^2 cases matricielles en O(1) appel
 * systeme, sans aucune boucle de desallocation ligne par ligne.
 */
void freeGraph(Graph *g) {
    if (g == NULL) {
        return;
    }

    free(g->A);
    free(g->colors);
    free(g->degrees);
    free((void *)g->labels);
    free(g);
}
