#ifndef ARBRE_H
#define ARBRE_H

#include <stdio.h>
#include <stdlib.h>

/* ============================================================================
 * ARBRE BINAIRE CHAÎNÉ (Reprise du TP0 pour le TP2)
 * ============================================================================ */
typedef struct noeud {
    char val;
    int num;
    struct noeud *filsG;
    struct noeud *filsD;
} noeud;

/* Fonctions de base issues du TP0 */
noeud *nouvNoeud(char carac);
noeud *RechercheNoeud(noeud *n, int num_noeud);
void insererFG(noeud *nouv, noeud *arbre, int num_parent);
void insererFD(noeud *nouv, noeud *arbre, int num_parent);
void parcoursPrefixe(noeud *n);
void parcoursInfixe(noeud *n);
void parcoursPostfixe(noeud *n);
void reinitialiserCompteurArbre(void);
void afficherTermeParenth(noeud *n);
void libererArbreBinaire(noeud **racine);

/* Fonctions utilitaires */
void exporterArbreDOT(noeud *racine, const char *fileName);

#endif /* ARBRE_H */
