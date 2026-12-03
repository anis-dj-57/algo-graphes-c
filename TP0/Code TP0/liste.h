#ifndef LISTE_H
#define LISTE_H

#include <stdio.h>
#include <stdlib.h>

/*
 * Structure "point"
 */
typedef struct point {
    int x, y;
} point;

/*
 * Structure "cellule"
 * Pour naviguer dans les deux sens
 */
typedef struct cellule {
    point som;
    struct cellule *suiv, *prec;
} cellule;

/* Prototypes imposés par le TD 11*/
cellule *NouvCel(point p);
void InsererCellule(int pl, cellule *cel, cellule *liste);
void SupprimeCellule(int pl, cellule *liste);
void Afficher(cellule *liste);

/* Fonctions complémentaires pour l'initialisation et le nettoyage */
cellule *creerSentinellePolygone(void);
void detruirePolygone(cellule **liste);

#endif /* LISTE_H */
