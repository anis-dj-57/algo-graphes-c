#include "graph.h"


/* ============================================================================
 * FONCTIONS INTERNES PRIVÉES (static)
 * Ces fonctions auxiliaires répondent à la Question 1 du TP1 pour compléter
 * l'algorithme de Welsh-Powell.
 * ============================================================================ */


/*
 * Cette fonction parcourt chaque ligne "i" de la matrice afin de
 * garantir que "g->degrees[i]" reflète exactement le nombre de voisins de "i".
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
 * Tri par dénombrement
 */
static void sortVerticesByDegree(const Graph *g, int *verticesOrder) {
    if (g == NULL || verticesOrder == NULL || g->n <= 0) {
        return;
    }

    int *count = (int *)calloc(g->n, sizeof(int));
    int *startPos = (int *)calloc(g->n, sizeof(int));

    if (count == NULL || startPos == NULL) {
        /* Repli sécurisé par sélection si la mémoire auxiliaire fait défaut,
         * mais la complexité du tri sera plus grande */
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

    /* Étape 1 : count[d] dénombre combien de sommets possèdent exactement le degré d */
    for (int u = 0; u < g->n; u++) {
        int d = g->degrees[u];
        if (d < 0) {
            d = 0;
        } else if (d >= g->n) {
            d = g->n - 1;
        }
        count[d]++;
    }

    /* Étape 2 : startPos[d]" indique l'indice exact où commence la tranche des sommets
     *  de degré d dans "verticesOrder" */
    int cumul = 0;
    for (int d = g->n - 1; d >= 0; d--) {
        startPos[d] = cumul;
        cumul += count[d];
    }

    /* Étape 3 : On parcourt les sommets de 0 à n - 1 et on place chaque sommet "u"
     * directement à sa position "startPos[g->degrees[u]]++" */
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
 * Alloue et initialise un graphe d'ordre "n" représenté par sa matrice
 * d'adjacence dynamique.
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

    /*
      * L'utilisation de calloc() pour chaque ligne garantit que toutes les entrées
      * A[i][j] sont initialisées à 0 (aucune arête).
     */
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
 * Ajoute une arête non orientée entre les sommets "u" et "v" dans un graphe simple.
 * Comme la relation d'incompatibilité est symétrique et iréflexive (Algorithmique
 * Avancée 4, slide 5 : A_ij = A_ji et A_ii = 0), on rejette les boucles (u == v) et
 * on met à jour A[u][v] et A[v][u] ainsi que les degrés correspondants.
 *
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
 * Vérifie si le sommet "vertex" possède au moins un voisin adjacent ayant déjà
 * reçu la couleur "color".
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
 * Voici les 3 éléments qui manquaient dans la fonction initiale :
 *   1. Le calcul préalable des degrés (via computeDegrees) et la remise à -1
 *      du tableau "g->colors" pour garantir l'état initial "non coloré".
 *   2. Le remplissage et le tri du tableau "verticesOrder" par ordre décroissant
 *      des degrés (via sortVerticesByDegree), alors que le code fourni allouait
 *      "verticesOrder" avec malloc() sans jamais l'initialiser.
 *   3. Dans la boucle interne (propagation de la couleur c aux sommets suivants
 *      v = verticesOrder[j]), la condition devait impérativement vérifier que v
 *      n'est PAS DÉJÀ COLORÉ ("g->colors[v] == -1") avant d'appeler
 *      "!neighborUsingColor(g, v, c)". Sans ce test, un sommet déjà coloré avec
 *      une couleur antérieure c' < c mais sans voisin de couleur c verrait sa
 *      couleur écrasée par c.
 */
void welshPowell(Graph *g) {
    if (g == NULL || g->n <= 0) {
        return;
    }

    /* 1. Mise à jour des degrés et réinitialisation de l'état de coloration */
    computeDegrees(g);
    for (int i = 0; i < g->n; i++) {
        g->colors[i] = -1;
    }

    /* 2. Tri des sommets par ordre décroissant de leurs degrés */
    int *verticesOrder = (int *)malloc(g->n * sizeof(int));
    if (verticesOrder == NULL) {
        fprintf(stderr, "Erreur : echec d'allocation pour verticesOrder.\n");
        return;
    }
    sortVerticesByDegree(g, verticesOrder);

    int c = 0; /* Identifiant de la couleur courante */

    /* 3. Parcours de la liste triée */
    for (int i = 0; i < g->n; i++) {
        int u = verticesOrder[i]; /* Sommet courant selon l'ordre décroissant des degrés */

        if (g->colors[u] == -1) {
            g->colors[u] = c;
            printf("Vertex %d: color %d\n", u, c);

            /*
             * On parcourt la suite de la liste triée pour propager la couleur "c"
             * à tout sommet "v" NON COLORÉ et non adjacent à un sommet de couleur "c".
             */
            for (int j = i + 1; j < g->n; j++) {
                int v = verticesOrder[j];

                if (g->colors[v] == -1 && !neighborUsingColor(g, v, c)) {
                    g->colors[v] = c;
                    printf("Vertex %d: color %d\n", v, c);
                }
            }

            c++;
            printf("\n");
        }
    }

    free(verticesOrder);
}



/*
 * Vérifie si la coloration obtenue dans "g->colors" respecte la définition
 * d'une coloration propre :
 *   1. Chaque sommet possède une couleur valide (g->colors[u] >= 0),
 *   2. Pour toute arête (u, v) in A, on a f(u) != f(v).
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
 * Affiche la matrice d'adjacence complète du graphe.
 */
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



/*
 * Affiche le degré de chaque sommet après mise à jour.
 */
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



/*
 * Affiche le nombre total de couleurs utilisées ainsi que la partition des
 * sommets par couleur.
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
                printf("%d ", i);
            }
        }
        printf("\n");
    }
}



/*
 * Exporte le graphe coloré au format DOT (Graphviz) pour permettre sa
 * visualisation graphique. Seule la partie triangulaire supérieure (j > i)
 * de la matrice symétrique A est parcourue pour ne pas dupliquer les arêtes.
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
    fprintf(f, "    node [style=filled];\n");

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

    /* Écriture des arêtes du graphe non orienté (parcours j > i) */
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
    printf("    Visualize: dot -Tpng %s -o graph.png\n\n", fileName);
}



/*
 * Libère proprement chaque ligne de la matrice d'adjacence, les tableaux
 * dynamiques et la structure englobante afin d'éviter toute fuite mémoire.
 */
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
