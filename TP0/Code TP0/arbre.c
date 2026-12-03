#include "arbre.h"


/*
 * Variable globale privée (static) au fichier arbre.c
 * Le qualificateur "static" garantit qu'aucun autre fichier ".c" ne peut
 * modifier ce compteur directement.
 */
static int compteurCreationBinaire = 1;
static int compteurCreationGen = 1;


/* ============================================================================
 * PARTIE 1 : ARBRE BINAIRE CHAÎNÉ (TD 12)
 * ============================================================================ */


void reinitialiserCompteurArbre(void) {
    compteurCreationBinaire = 1;
}



/*
 * Crée un noeud isolée.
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
 * Recherche un nœud par son numéro de création dans un arbre binaire quelconque.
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

void insererFG(noeud *nouv, noeud *arbre, int num_parent) {
    grefferNoeud(nouv, arbre, num_parent, 1);
}

void insererFD(noeud *nouv, noeud *arbre, int num_parent) {
    grefferNoeud(nouv, arbre, num_parent, 0);
}



/*
 * Les trois parcours en profondeur (DFS) d'un arbre binaire :
 * - Préfixe  : Traitement du Nœud -> Gauche -> Droite (affiche "BRAVO" au TD 12)
 * - Infixe   : Gauche -> Traitement du Nœud -> Droite
 * - Postfixe : Gauche -> Droite -> Traitement du Nœud
 */
void parcoursPrefixe(noeud *n) {
    if (n != NULL) {
        printf("%c", n->val);
        parcoursPrefixe(n->filsG);
        parcoursPrefixe(n->filsD);
    }
}

void parcoursInfixe(noeud *n) {
    if (n != NULL) {
        parcoursInfixe(n->filsG);
        printf("%c", n->val);
        parcoursInfixe(n->filsD);
    }
}

void parcoursPostfixe(noeud *n) {
    if (n != NULL) {
        parcoursPostfixe(n->filsG);
        parcoursPostfixe(n->filsD);
        printf("%c", n->val);
    }
}



/*
 * Affiche l'arbre sous la forme de la notation Caml (filsG, Racine, filsD)
 * Slide 17 du cours d'Algorithmique Avancée 3.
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
 * La libération d'un arbre doit être faite en postfixe car :
 * Si l'on appelait free(n) avant de libérer ses sous-arbres (comme en préfixe),
 * on détruirait les pointeurs "n->filsG" et "n->filsD" et on ne pourrait plus
 * accéder aux enfants pour les libérer ! On détruit donc d'abord Gauche, puis
 * Droite, et enfin la Racine.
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



/* ============================================================================
 * PARTIE 2 : EXTENSION À UN ARBRE GÉNÉRIQUE k-AIRE (TP0 - Partie B)
 * Représentation "Premier-Fils / Frère-Suivant" combinée au double chaînage.
 * ============================================================================
 * Comment étendre l'arbre binaire à un nombre quelconque d'enfants sans perdre
 * la souplesse mémoire ?
 * On fusionne l'arbre du TD 12 avec la liste doublement chaînée du TD 11 :
 * les enfants d'un même nœud "pere" forment une liste doublement chaînée
 * horizontale (via "frereSuiv" et "frerePrec") dont la tête est pointée par
 * "pere->premierFils" et la queue par "pere->dernierFils".
 */
noeudGen *nouvNoeudGen(char carac) {
    noeudGen *n = (noeudGen *)malloc(sizeof(noeudGen));
    if (n == NULL) {
        return NULL;
    }
    n->num = compteurCreationGen++;
    n->val = carac;
    n->premierFils = NULL;
    n->dernierFils = NULL;
    n->frereSuiv = NULL;
    n->frerePrec = NULL;
    return n;
}



/*
 * Ajoute un enfant en fin de fratrie grâce au pointeur
 * "dernierFils" maintenu dans le père.
 */
void ajouterEnfantGen(noeudGen *pere, noeudGen *enfant) {
    if (pere == NULL || enfant == NULL) {
        return;
    }

    enfant->frereSuiv = NULL;
    enfant->frerePrec = pere->dernierFils;

    if (pere->dernierFils != NULL) {
        /* Le père avait déjà au moins un enfant : on chaîne à la suite du dernier */
        pere->dernierFils->frereSuiv = enfant;
    } else {
        /* C'est le tout premier enfant de ce père */
        pere->premierFils = enfant;
    }
    pere->dernierFils = enfant;
}



/*
 * Traduction directe en C de l'algorithme PARCOURS-PRÉFIXE(x) de la slide 8
 * du cours d'Algorithmique Avancée 3 :
 *   1. Visiter x
 *   2. Pour chaque enfant de x (parcouru via la liste chaînée frereSuiv),
 *      appeler récursivement parcoursPrefixeGen.
 */
void parcoursPrefixeGen(noeudGen *n) {
    if (n == NULL) {
        return;
    }
    printf("%c ", n->val);
    for (noeudGen *f = n->premierFils; f != NULL; f = f->frereSuiv) {
        parcoursPrefixeGen(f);
    }
}

void parcoursPostfixeGen(noeudGen *n) {
    if (n == NULL) {
        return;
    }
    for (noeudGen *f = n->premierFils; f != NULL; f = f->frereSuiv) {
        parcoursPostfixeGen(f);
    }
    printf("%c ", n->val);
}



void libererArbreGen(noeudGen **racine) {
    if (racine == NULL || *racine == NULL) {
        return;
    }
    noeudGen *cour = (*racine)->premierFils;
    while (cour != NULL) {
        noeudGen *suiv = cour->frereSuiv;
        libererArbreGen(&cour);
        cour = suiv;
    }
    free(*racine);
    *racine = NULL;
}
