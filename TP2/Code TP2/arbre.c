#include "arbre.h"


/*
 * Variable globale privée (static) au fichier arbre.c
 * Le qualificateur "static" garantit qu'aucun autre fichier ".c" ne peut
 * altérer ce compteur directement en dehors des primitives du module.
 */
static int compteurCreationBinaire = 1;


/* ============================================================================
 * FONCTIONS INTERNES PRIVÉES (static)
 * ============================================================================ */


/*
 * FONCTION INTERNE PRIVÉE (static) : grefferNoeud
 * Factorise la logique commune à insererFG et insererFD.
 * Le paramètre "estGauche" vaut 1 pour une greffe à gauche, 0 pour la droite.
 */
static void grefferNoeud(noeud *nouv, noeud *arbre, int num_parent, int estGauche) {
    if (nouv == NULL || arbre == NULL) {
        return;
    }

    noeud *parent = RechercheNoeud(arbre, num_parent);
    if (parent == NULL) {
        printf("Insertion impossible : le noeud parent n°%d n'existe pas.\n", num_parent);
        return;
    }

    if (estGauche) {
        /* 1. Le nouveau nœud adopte à sa gauche l'ancien fils gauche du parent */
        nouv->filsG = parent->filsG;
        /* 2. Le parent pointe désormais vers le nouveau nœud comme fils gauche */
        parent->filsG = nouv;
    } else {
        nouv->filsD = parent->filsD;
        parent->filsD = nouv;
    }
}



/*
 * FONCTION INTERNE PRIVÉE (static)
 * Parcourt récursivement l'arbre binaire pour générer les nœuds réels (noirs)
 * et les nœuds fantômes (ronds blancs, lorsqu'un nœud possède un seul enfant)
 * conformément à la représentation visuelle de l'énoncé du TP2.
 */
static void ecrireNoeudDOT(FILE *f, noeud *n, int *compteurFantome) {
    if (n == NULL) {
        return;
    }

    fprintf(f, "    N%d [label=\"%c\", style=filled, fillcolor=black, fontcolor=white, shape=circle];\n",
            n->num, n->val);

    /* S'il est feuille, on n'ajoute pas de ronds blancs fantômes sous lui */
    if (n->filsG == NULL && n->filsD == NULL) {
        return;
    }

    /* Enfant gauche : réel ou fantôme blanc */
    if (n->filsG != NULL) {
        fprintf(f, "    N%d -> N%d;\n", n->num, n->filsG->num);
        ecrireNoeudDOT(f, n->filsG, compteurFantome);
    } else {
        int idFantome = (*compteurFantome)++;
        fprintf(f, "    G%d [label=\"\", style=filled, fillcolor=white, shape=circle];\n", idFantome);
        fprintf(f, "    N%d -> G%d;\n", n->num, idFantome);
    }

    /* Enfant droit : réel ou fantôme blanc */
    if (n->filsD != NULL) {
        fprintf(f, "    N%d -> N%d;\n", n->num, n->filsD->num);
        ecrireNoeudDOT(f, n->filsD, compteurFantome);
    } else {
        int idFantome = (*compteurFantome)++;
        fprintf(f, "    G%d [label=\"\", style=filled, fillcolor=white, shape=circle];\n", idFantome);
        fprintf(f, "    N%d -> G%d;\n", n->num, idFantome);
    }
}


/* ============================================================================
 * FONCTIONS PUBLIQUES
 * ============================================================================ */


void reinitialiserCompteurArbre(void) {
    compteurCreationBinaire = 1;
}



/*
 * Crée et initialise un nœud isolé (numéroté automatiquement à partir de 1).
 */
noeud *nouvNoeud(char carac) {
    noeud *element = (noeud *)malloc(sizeof(noeud));
    if (element == NULL) {
        fprintf(stderr, "Erreur : echec d'allocation memoire dans nouvNoeud.\n");
        return NULL;
    }

    element->val = carac;
    element->num = compteurCreationBinaire++;
    element->filsG = NULL;
    element->filsD = NULL;
    return element;
}



/*
 * Recherche un nœud par son numéro de création dans un arbre binaire quelconque
 * via un parcours en profondeur préfixe (DFS).
 */
noeud *RechercheNoeud(noeud *n, int num_noeud) {
    if (n == NULL) {
        return NULL;
    }
    if (n->num == num_noeud) {
        return n;
    }

    noeud *trouveAGauche = RechercheNoeud(n->filsG, num_noeud);
    if (trouveAGauche != NULL) {
        return trouveAGauche;
    }

    return RechercheNoeud(n->filsD, num_noeud);
}



void insererFG(noeud *nouv, noeud *arbre, int num_parent) {
    grefferNoeud(nouv, arbre, num_parent, 1);
}



void insererFD(noeud *nouv, noeud *arbre, int num_parent) {
    grefferNoeud(nouv, arbre, num_parent, 0);
}



/*
 * Les trois parcours en profondeur (DFS) d'un arbre binaire
 */
void parcoursPrefixe(noeud *n) {
    if (n != NULL) {
        printf("%c ", n->val);
        parcoursPrefixe(n->filsG);
        parcoursPrefixe(n->filsD);
    }
}



void parcoursInfixe(noeud *n) {
    if (n != NULL) {
        parcoursInfixe(n->filsG);
        printf("%c ", n->val);
        parcoursInfixe(n->filsD);
    }
}



void parcoursPostfixe(noeud *n) {
    if (n != NULL) {
        parcoursPostfixe(n->filsG);
        parcoursPostfixe(n->filsD);
        printf("%c ", n->val);
    }
}



/*
 * Affiche l'arbre sous la forme du terme parenthésé Caml (filsG, Racine, filsD)
 */
void afficherTermeParenth(noeud *n) {
    if (n == NULL) {
        printf("0");
        return;
    }
    printf("(");
    afficherTermeParenth(n->filsG);
    printf(", '%c', ", n->val);
    afficherTermeParenth(n->filsD);
    printf(")");
}



/*
 * Exporte l'arbre binaire au format DOT (Graphviz) avec les nœuds noirs et
 * les nœuds fantômes blancs illustrant l'orientation gauche/droite des feuilles.
 */
void exporterArbreDOT(noeud *racine, const char *fileName) {
    if (racine == NULL || fileName == NULL) {
        return;
    }

    FILE *f = fopen(fileName, "w");
    if (!f) {
        perror("Erreur lors de la creation du fichier DOT de l'arbre");
        return;
    }

    fprintf(f, "digraph ArbreEtudiant {\n");
    int compteurFantome = 1;
    ecrireNoeudDOT(f, racine, &compteurFantome);
    fprintf(f, "}\n");
    fclose(f);

    printf("==> DOT file written: %s\n", fileName);
    printf("    Visualize: dot -Tpng %s -o %s.png\n\n", fileName, fileName);
}



/*
 * Libération totale de l'arbre binaire selon un schéma postfixe strict :
 * les sous-arbres gauche et droit sont intégralement libérés avant leur père.
 */
void libererArbreBinaire(noeud **racine) {
    if (racine == NULL || *racine == NULL) {
        return;
    }
    libererArbreBinaire(&((*racine)->filsG));
    libererArbreBinaire(&((*racine)->filsD));
    free(*racine);
    *racine = NULL;
}
