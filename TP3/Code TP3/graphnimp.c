#include "graphnimp.h"


/*
 * FONCTION INTERNE PRIVEE (static) : insererTeteAdj
 * Insere un nouveau maillon d'adjacence en tete d'une liste doublement chainee
 * en temps constant O(1).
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
 * FONCTION INTERNE PRIVEE (static) : retirerNoeudAdj
 * Parcourt la liste doublement chainee en O(d) pour localiser le voisin cible
 * et le dechaine proprement sans avoir besoin d'un pointeur "precedent" externe.
 */
static int retirerNoeudAdj(arcAdj **tete, int voisinCible) {
    arcAdj *cour = *tete;
    while (cour != NULL && cour->voisin != voisinCible) {
        cour = cour->suiv;
    }
    if (cour == NULL) {
        return 0; /* L'arc n'existait pas */
    }

    /* Si le maillon a un predecesseur, on le relie au successeur ; sinon on decale la tete */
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
 * FONCTION INTERNE PRIVEE (static) : detruireListeAdj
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
 * Ajoute un arc (src -> dest) en temps constant O(1).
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
