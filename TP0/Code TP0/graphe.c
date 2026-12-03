#include "graphe.h"


/*
 * FONCTION INTERNE PRIVÉE (static) : insererTeteAdj
 */
static void insererTeteAdj(arcAdj **tete, int voisin, int poids) {
    arcAdj *nouv = (arcAdj *)malloc(sizeof(arcAdj));
    if (nouv == NULL) {
        return;
    }

    nouv->voisin = voisin;
    nouv->poids = poids;
    nouv->prec = NULL;
    nouv->suiv = *tete;

    if (*tete != NULL) {
        (*tete)->prec = nouv;
    }
    *tete = nouv;
}



/*
 * FONCTION INTERNE PRIVÉE (static) : retirerNoeudAdj
 * Parcourt la liste doublement chaînée pour localiser le voisin cible et le
 * déchaîne proprement.
 */
static int retirerNoeudAdj(arcAdj **tete, int voisinCible) {
    arcAdj *cour = *tete;
    while (cour != NULL && cour->voisin != voisinCible) {
        cour = cour->suiv;
    }
    if (cour == NULL) {
        return 0; /* L'arc n'existait pas */
    }

    /* Si le maillon a un prédécesseur, on le relie au successeur ; sinon on décale la tête */
    if (cour->prec != NULL) {
        cour->prec->suiv = cour->suiv;
    } else {
        *tete = cour->suiv;
    }

    if (cour->suiv != NULL) {
        cour->suiv->prec = cour->prec;
    }

    free(cour);
    return 1;
}



/*
 * FONCTION INTERNE PRIVÉE (static) : detruireListeAdj
 */
static void detruireListeAdj(arcAdj **tete) {
    arcAdj *cour = *tete;
    while (cour != NULL) {
        arcAdj *suiv = cour->suiv;
        free(cour);
        cour = suiv;
    }
    *tete = NULL;
}



/*
 * Alloue un graphe vide d'ordre "nbSommets".
 * L'empreinte mémoire totale du graphe sera en O(|V| + |E|), ce qui est optimal
 * pour les réseaux réels creux (sparse) (slide 14 à 16 d'Algo Avancée 2).
 */
graphe *creerGraphe(int nbSommets, int estOriente) {
    if (nbSommets <= 0) {
        return NULL;
    }

    graphe *g = (graphe *)malloc(sizeof(graphe));
    if (g == NULL) {
        return NULL;
    }

    g->noeuds = (sommet *)malloc((size_t)nbSommets * sizeof(sommet));
    if (g->noeuds == NULL) {
        free(g);
        return NULL;
    }

    g->nbSommets = nbSommets;
    g->nbAretes = 0;
    g->estOriente = estOriente;

    for (int i = 0; i < nbSommets; i++) {
        g->noeuds[i].id = i;
        g->noeuds[i].successeurs = NULL;
        g->noeuds[i].predecesseurs = NULL;
    }
    return g;
}



/*
 * Ajoute un arc (src -> dest).
 * Conformément à la slide 8 d'Algorithmique Avancée 2 :
 *   - "dest" est ajouté dans la liste des successeurs de "src",
 *   - "src" est ajouté dans la liste des prédécesseurs de "dest".
 * Si le graphe est non orienté, on ajoute également la liaison symétrique.
 */
void ajouterArc(graphe *g, int src, int dest, int poids) {
    if (g == NULL || src < 0 || src >= g->nbSommets || dest < 0 || dest >= g->nbSommets) {
        return;
    }

    insererTeteAdj(&(g->noeuds[src].successeurs), dest, poids);
    insererTeteAdj(&(g->noeuds[dest].predecesseurs), src, poids);

    if (!g->estOriente && src != dest) {
        insererTeteAdj(&(g->noeuds[dest].successeurs), src, poids);
        insererTeteAdj(&(g->noeuds[src].predecesseurs), dest, poids);
    }
    g->nbAretes++;
}

void supprimerArc(graphe *g, int src, int dest) {
    if (g == NULL || src < 0 || src >= g->nbSommets || dest < 0 || dest >= g->nbSommets) {
        return;
    }

    if (retirerNoeudAdj(&(g->noeuds[src].successeurs), dest)) {
        retirerNoeudAdj(&(g->noeuds[dest].predecesseurs), src);
        if (!g->estOriente && src != dest) {
            retirerNoeudAdj(&(g->noeuds[dest].successeurs), src);
            retirerNoeudAdj(&(g->noeuds[src].predecesseurs), dest);
        }
        g->nbAretes--;
    }
}



void afficherGraphe(graphe *g) {
    if (g == NULL) {
        return;
    }
    printf("Graphe (%s) : %d sommets, %d aretes/arcs\n",
           g->estOriente ? "Oriente" : "Non oriente", g->nbSommets, g->nbAretes);

    for (int i = 0; i < g->nbSommets; i++) {
        printf("  Noeud %d | Successeurs : ", i + 1);
        for (arcAdj *s = g->noeuds[i].successeurs; s != NULL; s = s->suiv) {
            printf("-> %d (poids %d) ", s->voisin + 1, s->poids);
        }
        printf("| Predecesseurs : ");
        for (arcAdj *p = g->noeuds[i].predecesseurs; p != NULL; p = p->suiv) {
            printf("<- %d ", p->voisin + 1);
        }
        printf("\n");
    }
}



void libererGraphe(graphe **g) {
    if (g == NULL || *g == NULL) {
        return;
    }
    for (int i = 0; i < (*g)->nbSommets; i++) {
        detruireListeAdj(&((*g)->noeuds[i].successeurs));
        detruireListeAdj(&((*g)->noeuds[i].predecesseurs));
    }
    free((*g)->noeuds);
    free(*g);
    *g = NULL;
}
