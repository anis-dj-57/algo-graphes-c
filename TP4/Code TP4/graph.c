#include "graph.h"


/* ============================================================================
 * FONCTIONS INTERNES PRIVÉES (static)
 * ============================================================================ */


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



static void sortVerticesByDegree(Graph *g, int *verticesOrder) {
    if (g == NULL || verticesOrder == NULL || g->n <= 0) {
        return;
    }

    int *count = (int *)calloc(g->n, sizeof(int));
    int *startPos = (int *)calloc(g->n, sizeof(int));

    if (count == NULL || startPos == NULL) {
        /* Repli sécurisé par sélection en O(N^2) si la mémoire auxiliaire manque */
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

    /* Étape 1 : count[d] compte le nombre de sommets ayant exactement le degré d */
    for (int u = 0; u < g->n; u++) {
        int d = g->degrees[u];
        if (d < 0) {
            d = 0;
        } else if (d >= g->n) {
            d = g->n - 1;
        }
        count[d]++;
    }

    /* Étape 2 : cumul à rebours de d = N - 1 jusqu'à 0 pour déterminer l'indice
     * de départ "startPos[d]" de chaque tranche de degré dans le tableau trié */
    int cumul = 0;
    for (int d = g->n - 1; d >= 0; d--) {
        startPos[d] = cumul;
        cumul += count[d];
    }

    /* Étape 3 : placement direct de chaque sommet "u" en O(N) */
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
 * Paramètres :
 *   - g       : pointeur sur le graphe à colorier.
 *   - verbose : 1 pour afficher la trace détaillée, 0 pour le mode benchmark.
 *   - outIC   : s'il n'est pas NULL, reçoit le nombre exact d'opérations
 *               élémentaires (Instruction Count).
 */
static void runWelshPowellCore(Graph *g, int verbose, unsigned long long *outIC) {
    if (g == NULL || g->n <= 0) {
        return;
    }

    /* Entier 64 bits non signé : évite l'overflow sur les grands graphes (N=10000). */
    unsigned long long ic = 0ULL;

    /* 1. Calcul des degrés en O(N^2) et initialisation explicite de TOUTES
     *    les cases du tableau "g->colors" à -1 (corrige le bug d'initialisation
     *    partielle "int color[MAX_VERTICES] = {-1};" du code de ChatGPT) */
    computeDegrees(g);
    ic += (unsigned long long)g->n * (unsigned long long)g->n;

    for (int i = 0; i < g->n; i++) {
        g->colors[i] = -1;
    }
    ic += (unsigned long long)g->n;

    /* 2. Tri des sommets par ordre décroissant des degrés en O(N) */
    int *verticesOrder = (int *)malloc(g->n * sizeof(int));
    if (verticesOrder == NULL) {
        fprintf(stderr, "Erreur : echec d'allocation pour verticesOrder.\n");
        return;
    }
    sortVerticesByDegree(g, verticesOrder);
    ic += 3ULL * (unsigned long long)g->n;

    int c = 0; /* Identifiant de la couleur courante */

    /*
     * 3. Parcours complet selon l'algorithme du cours :
     *    - Boucle externe : trouve le premier sommet "u" non encore coloré et
     *      lui attribue la plus petite couleur "c" non encore utilisée.
     *    - Boucle interne : parcourt TOUTE la suite de la liste triée (j = i+1..N-1)
     *      pour propager cette même couleur "c" à tous les sommets "v" non colorés
     *      et non adjacents aux sommets déjà colorés avec "c".
     */
    for (int i = 0; i < g->n; i++) {
        int u = verticesOrder[i];
        ic++;

        if (g->colors[u] == -1) {
            g->colors[u] = c;
            if (verbose) {
                printf("Vertex %d: color %d\n", u, c);
            }

            for (int j = i + 1; j < g->n; j++) {
                int v = verticesOrder[j];
                ic++;

                if (g->colors[v] == -1) {
                    /* Vérification d'adjacence avec les sommets déjà de couleur c */
                    int conflict = 0;
                    for (int w = 0; w < g->n; w++) {
                        ic++;
                        /*
                         * Optimisation du cache L1 par court-circuit logique (&&) :
                         * On teste d'abord "g->colors[w] == c" sur le vecteur 1D
                         * (qui tient intégralement dans le cache L1) avant d'accéder
                         * à la ligne "g->A[v][w]" de la matrice 2D en RAM.
                         */
                        if (g->colors[w] == c && g->A[v][w] == 1) {
                            conflict = 1;
                            break;
                        }
                    }

                    if (!conflict) {
                        g->colors[v] = c;
                        if (verbose) {
                            printf("Vertex %d: color %d\n", v, c);
                        }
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

    if (outIC != NULL) {
        *outIC = ic;
    }
}


/* ============================================================================
 * FONCTIONS PUBLIQUES
 * ============================================================================ */


/*
 * Alloue et initialise un graphe d'ordre "n" sur le tas. L'emploi de calloc()
 * garantit que la matrice d'adjacence A est intégralement initialisée à 0 dès
 * sa création (contrairement à la variable locale non initialisée
 * "struct Graph graph;" dans le main() de ChatGPT).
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

    if (g->A == NULL || g->colors == NULL || g->degrees == NULL) {
        fprintf(stderr, "Erreur fatale : echec d'allocation des tableaux du graphe.\n");
        free(g->A);
        free(g->colors);
        free(g->degrees);
        free(g);
        return NULL;
    }

    for (int i = 0; i < n; i++) {
        g->A[i] = (int *)calloc(n, sizeof(int));
        if (g->A[i] == NULL) {
            for (int k = 0; k < i; k++) {
                free(g->A[k]);
            }
            free(g->A);
            free(g->colors);
            free(g->degrees);
            free(g);
            return NULL;
        }
        g->colors[i] = -1;
        g->degrees[i] = 0;
    }

    return g;
}



/*
 * Ajoute une arête non orientée entre "u" et "v" dans un graphe simple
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
 * Teste en O(N) si le sommet "vertex" possède au moins un voisin déjà coloré
 * avec la couleur "color".
 */
int neighborUsingColor(Graph *g, int vertex, int color) {
    if (g == NULL || vertex < 0 || vertex >= g->n) {
        return 0;
    }

    for (int i = 0; i < g->n; i++) {
        if (g->colors[i] == color && g->A[vertex][i] == 1) {
            return 1;
        }
    }
    return 0;
}



/*
 * Exécution publique verbeuse de l'algorithme de Welsh-Powell corrigé.
 */
void welshPowell(Graph *g) {
    runWelshPowellCore(g, 1, NULL);
}



/*
 * Exécution silencieuse de l'algorithme de Welsh-Powell corrigé retournant le
 * nombre exact d'opérations élémentaires (IC) pour les benchmarks.
 */
unsigned long long welshPowellSilent(Graph *g) {
    unsigned long long ic = 0ULL;
    runWelshPowellCore(g, 0, &ic);
    return ic;
}


/* ============================================================================
 * GÉNÉRATEUR D'ERDŐS-RÉNYI ET CALCUL DE COMPLEXITÉ SPATIALE
 * ============================================================================ */


/*
 * Génère un graphe aléatoire selon le modèle d'Erdős-Rényi G(N, p), où chaque
 * paire {u, v} parmi les N(N-1)/2 paires possibles est reliée indépendamment
 * avec la probabilité p.
 */
void generateRandomGraphErdosRenyi(Graph *g, double probability) {
    if (g == NULL || g->n <= 1 || probability <= 0.0) {
        return;
    }

    int threshold = (int)(probability * 10000.0);
    for (int i = 0; i < g->n; i++) {
        for (int j = i + 1; j < g->n; j++) {
            if ((rand() % 10000) < threshold) {
                addEdge(g, i, j);
            }
        }
    }
}



/*
 * Calcule le nombre exact de cases entières (int) allouées dans la structure
 * Graph pour un ordre N :
 *   - N * N cases pour la matrice d'adjacence A
 *   - N cases pour le tableau des degrés (degrees)
 *   - N cases pour le tableau des couleurs (colors)
 * Soit un total de N^2 + 2N cases.
 */
unsigned long long computeGraphMemoryCells(int n) {
    if (n <= 0) {
        return 0ULL;
    }
    unsigned long long uN = (unsigned long long)n;
    return (uN * uN) + (2ULL * uN);
}



/*
 * Calcule l'empreinte mémoire exacte en octets occupée par les tableaux de
 * données de la structure Graph : (N^2 + 2N) * sizeof(int) = 4 * (N^2 + 2N) octets.
 */
unsigned long long computeGraphMemoryBytes(int n) {
    return computeGraphMemoryCells(n) * (unsigned long long)sizeof(int);
}



/*
 * Vérifie en O(N^2) si la coloration présente dans "g->colors" est propre.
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
 * Retourne le nombre total de couleurs utilisées dans "g->colors".
 */
int countUsedColors(Graph *g) {
    if (g == NULL) {
        return 0;
    }

    int nbColors = 0;
    for (int i = 0; i < g->n; i++) {
        if (g->colors[i] >= nbColors) {
            nbColors = g->colors[i] + 1;
        }
    }
    return nbColors;
}




void displayAdjacency(Graph *g) {
    if (g == NULL) {
        return;
    }

    printf("adjacency matrix:\n");
    printf("   ");
    for (int i = 0; i < g->n; i++) {
        printf("%d ", i);
    }
    printf("\n");

    for (int i = 0; i < g->n; i++) {
        printf("%d: ", i);
        for (int j = 0; j < g->n; j++) {
            printf("%d ", g->A[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}




void displayDegres(Graph *g) {
    if (g == NULL) {
        return;
    }

    computeDegrees(g);
    printf("Vertices degrees:\n");
    for (int i = 0; i < g->n; i++) {
        printf("Vertex %d: degree=%d\n", i, g->degrees[i]);
    }
    printf("\n");
}




void displayColoring(Graph *g) {
    if (g == NULL) {
        return;
    }

    int nbColors = countUsedColors(g);
    printf("Coloring:\n");
    printf("Number of colors: %d\n\n", nbColors);

    for (int c = 0; c < nbColors; c++) {
        printf("Color %d: ", c);
        for (int i = 0; i < g->n; i++) {
            if (g->colors[i] == c) {
                printf("%d ", i);
            }
        }
        printf("\n");
    }
}




void dotExport(Graph *g, char *fileName) {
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
        fprintf(f, "    %d [fillcolor=%s, label=\"%d\\n(c%d)\"];\n",
                i, htmlColor, i, c);
    }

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




void freeGraph(Graph *g) {
    if (g == NULL) {
        return;
    }

    for (int i = 0; i < g->n; i++) {
        free(g->A[i]);
    }
    free(g->A);
    free(g->colors);
    free(g->degrees);
    free(g);
}
