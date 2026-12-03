#ifndef ARBRE_H
#define ARBRE_H

#include <stdio.h>
#include <stdlib.h>

/* ============================================================================
 * PARTIE 1 : ARBRE BINAIRE CHAÎNÉ (TD 12)
 * ============================================================================ */
typedef struct noeud {
    char val;
    int num;
    struct noeud *filsG;
    struct noeud *filsD;
} noeud;

/* Fonctions demandées dans le TD 12 */
noeud *nouvNoeud(char carac);
noeud *RechercheNoeud(noeud *n, int num_noeud);
void insererFG(noeud *nouv, noeud *arbre, int num_parent);
void insererFD(noeud *nouv, noeud *arbre, int num_parent);
void parcoursPrefixe(noeud *n);

/* Fonctions additionnelles (parcours infixe/postfixe, notation Caml, libération) */
void reinitialiserCompteurArbre(void);
void parcoursInfixe(noeud *n);
void parcoursPostfixe(noeud *n);
void afficherTermeParenth(noeud *n);
void libererArbreBinaire(noeud **racine);

/* ============================================================================
 * PARTIE 2 : EXTENSION À UN ARBRE GÉNÉRIQUE k-AIRE (TP0 - Partie B)
 * Représentation "Premier-Fils / Frère-Suivant" combinée au double chaînage.
 * ============================================================================ */
typedef struct noeudGen {
    int num;
    char val;
    struct noeudGen *premierFils; /* Tête de la liste des enfants de ce nœud */
    struct noeudGen *dernierFils; /* Queue de la liste des enfants */
    struct noeudGen *frereSuiv;   /* Frère suivant dans la liste du même père */
    struct noeudGen *frerePrec;   /* Frère précédent (double chaînage du TD 11) */
} noeudGen;

noeudGen *nouvNoeudGen(char carac);
void ajouterEnfantGen(noeudGen *pere, noeudGen *enfant);
void parcoursPrefixeGen(noeudGen *n);
void parcoursPostfixeGen(noeudGen *n);
void libererArbreGen(noeudGen **racine);

#endif /* ARBRE_H */
