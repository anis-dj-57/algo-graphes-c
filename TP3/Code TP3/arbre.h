#ifndef ARBRE_H
#define ARBRE_H

#include <stdio.h>
#include <stdlib.h>

/* ============================================================================
 * PARTIE 1 : ARBRE BINAIRE CHAINE (BASE DU TP0)
 * Structure initiale ou chaque sommet possede exactement deux pointeurs fixes
 * vers ses sous-arbres gauche (filsG) et droit (filsD).
 * ============================================================================ */
typedef struct noeud {
    char val;
    int num;
    struct noeud *filsG;
    struct noeud *filsD;
} noeud;

/* Primitives de base sur l'arbre binaire */
noeud *nouvNoeud(char carac);
noeud *RechercheNoeud(noeud *n, int num_noeud);
void insererFG(noeud *nouv, noeud *arbre, int num_parent);
void insererFD(noeud *nouv, noeud *arbre, int num_parent);
void parcoursPrefixe(noeud *n);

/* Primitives complementaires (parcours infixe/postfixe, notation triplet, liberation) */
void reinitialiserCompteurArbre(void);
void parcoursInfixe(noeud *n);
void parcoursPostfixe(noeud *n);
void afficherTermeParenth(noeud *n);
void libererArbreBinaire(noeud **racine);

/* ============================================================================
 * PARTIE 2 : TRANSFORMATION EN ARBRE QUELCONQUE k-AIRE (TP3 - Question 1)
 * Representation "Premier-Fils / Frere-Suivant" combinee au double chainage :
 * les deux pointeurs fixes (filsG, filsD) sont remplaces par une liste
 * doublement chainee regroupant la fratrie des enfants d'un meme pere.
 * Note : Cette partie était déjà plus ou moins présente dans le code du TP0.
 * ============================================================================ */
typedef struct noeudGen {
    int num;
    char val;
    struct noeudGen *premierFils; /* Tete de la liste chainee des enfants */
    struct noeudGen *dernierFils; /* Queue de la liste des enfants (ajout en O(1)) */
    struct noeudGen *frereSuiv;   /* Frere suivant dans la liste du meme pere */
    struct noeudGen *frerePrec;   /* Frere precedent dans la liste du meme pere */
} noeudGen;

noeudGen *nouvNoeudGen(char carac);
void ajouterEnfantGen(noeudGen *pere, noeudGen *enfant);
void parcoursPrefixeGen(noeudGen *n);
void parcoursPostfixeGen(noeudGen *n);
void libererArbreGen(noeudGen **racine);

#endif /* ARBRE_H */
