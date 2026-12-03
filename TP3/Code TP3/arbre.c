#include "arbre.h"


/* ============================================================================
 * VARIABLES ET FONCTIONS INTERNES PRIVEES (static)
 * ============================================================================ */

static int compteurCreationBinaire = 1;
static int compteurCreationGen = 1;


/*
 * FONCTION INTERNE PRIVEE (static)
 * Factorise la logique d'insertion par decalage pour insererFG et insererFD.
 * Le parametre "cibleLien" pointe directement sur l'attribut "parent->filsG"
 * ou "parent->filsD" a modifier, tandis que "ancienSousArbre" pointe sur le
 * champ du nouveau noeud qui recueillera l'eventuel sous-arbre deja present.
 */
static void grefferNoeud(noeud **cibleLien, noeud **ancienSousArbre, noeud *nouv) {
    if (cibleLien == NULL || ancienSousArbre == NULL || nouv == NULL) {
        return;
    }

    *ancienSousArbre = *cibleLien;
    *cibleLien = nouv;
}


/* ============================================================================
 * PARTIE 1 : IMPLEMENTATION DE L'ARBRE BINAIRE CHAINE
 * ============================================================================ */

void reinitialiserCompteurArbre(void) {
    compteurCreationBinaire = 1;
    compteurCreationGen = 1;
}



/*
 * Alloue et initialise un nouveau noeud d'arbre binaire.
 * Chaque noeud recoit un numero d'ordre de creation unique auto-incremente.
 */
noeud *nouvNoeud(char carac) {
    noeud *nouv = (noeud *)malloc(sizeof(noeud));
    if (nouv == NULL) {
        fprintf(stderr, "Erreur fatale : echec d'allocation dans nouvNoeud.\n");
        return NULL;
    }

    nouv->val = carac;
    nouv->num = compteurCreationBinaire++;
    nouv->filsG = NULL;
    nouv->filsD = NULL;
    return nouv;
}



/*
 * Localise un noeud par son numero de creation via un parcours en profondeur
 * (DFS) prefixe : on inspecte la racine courante, puis le sous-arbre gauche,
 * et enfin le sous-arbre droit uniquement si la recherche a gauche a echoue.
 */
noeud *RechercheNoeud(noeud *n, int num_noeud) {
    if (n == NULL) {
        return NULL;
    }
    if (n->num == num_noeud) {
        return n;
    }

    noeud *trouveGauche = RechercheNoeud(n->filsG, num_noeud);
    if (trouveGauche != NULL) {
        return trouveGauche;
    }

    return RechercheNoeud(n->filsD, num_noeud);
}



/*
 * Insere le noeud "nouv" en tant que fils gauche du noeud portant le numero
 * "num_parent". Si ce parent possedait deja un fils gauche, celui-ci devient
 * le fils gauche de "nouv".
 */
void insererFG(noeud *nouv, noeud *arbre, int num_parent) {
    if (nouv == NULL || arbre == NULL) {
        return;
    }

    noeud *parent = RechercheNoeud(arbre, num_parent);
    if (parent != NULL) {
        grefferNoeud(&(parent->filsG), &(nouv->filsG), nouv);
    } else {
        fprintf(stderr, "Insertion FG impossible : noeud parent %d introuvable.\n",
                num_parent);
    }
}



/*
 * Insere le noeud "nouv" en tant que fils droit du noeud portant le numero
 * "num_parent". Si ce parent possedait deja un fils droit, celui-ci devient
 * le fils droit de "nouv".
 */
void insererFD(noeud *nouv, noeud *arbre, int num_parent) {
    if (nouv == NULL || arbre == NULL) {
        return;
    }

    noeud *parent = RechercheNoeud(arbre, num_parent);
    if (parent != NULL) {
        grefferNoeud(&(parent->filsD), &(nouv->filsD), nouv);
    } else {
        fprintf(stderr, "Insertion FD impossible : noeud parent %d introuvable.\n",
                num_parent);
    }
}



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
 * Affiche l'arbre binaire sous la forme fonctionnelle parenthesee (g, r, d)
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
 * Liberation memoire integrale de l'arbre binaire selon un ordre strictement
 * postfixe : les sous-arbres gauche et droit sont desalloues avant leur racine.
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
 * PARTIE 2 : TRANSFORMATION EN ARBRE QUELCONQUE k-AIRE (TP3 - Question 1)
 * ============================================================================ */

/*
 * Alloue et initialise un noeud d'arbre generique k-aire.
 * Tous les pointeurs de filiation (premierFils, dernierFils) et de fratrie
 * horizontale (frereSuiv, frerePrec) sont initialises a NULL.
 */
noeudGen *nouvNoeudGen(char carac) {
    noeudGen *nouv = (noeudGen *)malloc(sizeof(noeudGen));
    if (nouv == NULL) {
        fprintf(stderr, "Erreur fatale : echec d'allocation dans nouvNoeudGen.\n");
        return NULL;
    }

    nouv->num = compteurCreationGen++;
    nouv->val = carac;
    nouv->premierFils = NULL;
    nouv->dernierFils = NULL;
    nouv->frereSuiv = NULL;
    nouv->frerePrec = NULL;
    return nouv;
}



/*
 * Rattache "enfant" a la fin de la liste doublement chainee des fils de "pere".
 * Grace au maintien du pointeur de queue "pere->dernierFils", l'insertion d'un
 * nouvel enfant s'effectue en temps constant O(1) sans avoir a parcourir les
 * freres precedemment inseres :
 *   - Si "pere" n'avait aucun enfant, "premierFils" et "dernierFils" pointent
 *     tous deux sur "enfant".
 *   - Sinon, "enfant" est accroche apres "dernierFils" par un double chainage
 *     symetrique (frerePrec / frereSuiv), puis "dernierFils" est decale sur lui.
 */
void ajouterEnfantGen(noeudGen *pere, noeudGen *enfant) {
    if (pere == NULL || enfant == NULL) {
        return;
    }

    enfant->frereSuiv = NULL;
    enfant->frerePrec = pere->dernierFils;

    if (pere->premierFils == NULL) {
        pere->premierFils = enfant;
        pere->dernierFils = enfant;
    } else {
        pere->dernierFils->frereSuiv = enfant;
        pere->dernierFils = enfant;
    }
}



/*
 * Parcours prefixe :
 * le sommet courant est visite avant la boucle parcourant la liste chainee de
 * ses enfants de "premierFils" jusqu'a NULL via "frereSuiv".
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



/*
 * Parcours postfixe :
 * toute la liste chainee des enfants est exploree recursivement avant de visiter
 * le sommet pere.
 */
void parcoursPostfixeGen(noeudGen *n) {
    if (n == NULL) {
        return;
    }

    for (noeudGen *f = n->premierFils; f != NULL; f = f->frereSuiv) {
        parcoursPostfixeGen(f);
    }
    printf("%c ", n->val);
}



/*
 * Destruction recursive postfixe d'un arbre k-aire.
 * On sauvegarde "suiv = f->frereSuiv" avant chaque appel recursif afin de ne
 * pas perdre la suite de la fratrie lorsque l'enfant courant "f" est libere.
 */
void libererArbreGen(noeudGen **racine) {
    if (racine == NULL || *racine == NULL) {
        return;
    }

    noeudGen *f = (*racine)->premierFils;
    while (f != NULL) {
        noeudGen *suiv = f->frereSuiv;
        libererArbreGen(&f);
        f = suiv;
    }

    free(*racine);
    *racine = NULL;
}
