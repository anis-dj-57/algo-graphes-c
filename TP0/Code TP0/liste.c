#include "liste.h"


/*
 * FONCTION INTERNE PRIVÉE (static) : localiserRang
 * Tant l'insertion (InsererCellule) que la suppression (SupprimeCellule)
 * doivent d'abord se déplacer jusqu'au maillon d'indice "pl". Factoriser cette
 * traversée évite de dupliquer la boucle de parcours des pointeurs
 */
static cellule *localiserRang(cellule *sentinelle, int cible) {
    if (sentinelle == NULL || cible < 0) {
        return NULL;
    }

    cellule *curseur = sentinelle;
    int pas = 0;

    while (curseur != NULL && pas < cible) {
        curseur = curseur->suiv;
        pas++;
    }
    return curseur;
}



/*
 * Allocation et initialisation d'un maillon.
 */
cellule *NouvCel(point p) {
    cellule *nouveau = (cellule *)malloc(sizeof(cellule));
    if (nouveau == NULL) {
        fprintf(stderr, "Erreur fatale : allocation memoire echouée dans NouvCel.\n");
        // Grace à stderr, le message d'erreur s'affichera instantanément
        return NULL;
    }

    nouveau->som = p;
    nouveau->suiv = NULL;
    nouveau->prec = NULL;
    return nouveau;
}



/*
 * Rôle et fonctionnement de la sentinelle (Rang 0):
 * Les signatures imposées par le TD 11 InsererCellule et SupprimeCellule passent
 * le pointeur de tête par valeur (simple pointeur) et ne retournent rien. Si l'on
 * supprimait ou déplaçait le tout premier maillon, le main() perdrait l'adresse
 * de début de liste. Cette fonction crée donc une "cellule fantôme" fixe en
 * position 0 : le main() pointe toujours sur elle, et les vrais sommets du polygone
 * sont accrochés à partir du rang 1.
 *
 * Plus-value du compteur intégré :
 * Comme cette cellule fantôme ne représente aucun vrai point géométrique, ses
 * coordonnées (x, y) sont inutilisées. On recycle donc son champ "som.x" en un
 * compteur initialisé à 0, puis mis à jour à chaque ajout ou retrait (+1 / -1).
 * On connaît ainsi la taille exacte du polygone instantanément en O(1) sans
 * jamais avoir à reparcourir toute la liste pour vérifier une position "pl".
 */
cellule *creerSentinellePolygone(void) {
    point compteurInitial = {0, 0};
    return NouvCel(compteurInitial);
}



/*
 * Insère le maillon "cel" juste après la position "pl" dans "liste".
 */
void InsererCellule(int pl, cellule *cel, cellule *liste) {
    if (liste == NULL || cel == NULL) {
        return;
    }

    /* Vérification immédiate en O(1) grace au compteur stocké dans la sentinelle */
    if (pl < 0 || pl > liste->som.x) {
        printf("Insertion refusee : la position %d est hors des bornes [0..%d].\n",
               pl, liste->som.x);
        return;
    }

    cellule *pivot = localiserRang(liste, pl);
    if (pivot == NULL) {
        return;
    }

    /* On prépare les deux bras du nouveau maillon "cel" */
    cel->suiv = pivot->suiv;
    cel->prec = pivot;

    /* On raccorde le maillon situé après "pivot" (s'il existe) vers "cel" */
    if (pivot->suiv != NULL) {
        pivot->suiv->prec = cel;
    }

    /* On raccorde "pivot" vers "cel" */
    pivot->suiv = cel;

    /* Incrémentation du nombre de sommets dans la sentinelle */
    liste->som.x++;
}



/*
 * Supprime le maillon situé exactement à la position "pl" (pl >= 1).
 */
void SupprimeCellule(int pl, cellule *liste) {
    if (liste == NULL || pl <= 0 || pl > liste->som.x) {
        printf("Suppression refusee : aucune cellule réelle au rang %d.\n", pl);
        return;
    }

    cellule *cible = localiserRang(liste, pl);
    if (cible == NULL) {
        return;
    }

    /* Le maillon avant "cible" saute par-dessus "cible" pour viser le suivant */
    cible->prec->suiv = cible->suiv;

    /* Si "cible" n'était pas en fin de liste, le suivant vise désormais l'avant */
    if (cible->suiv != NULL) {
        cible->suiv->prec = cible->prec;
    }

    /* Restitution de l'espace mémoire au système et mise à jour du compteur */
    free(cible);
    liste->som.x--;
}



/*
 * Parcours séquentiel du polygone du premier sommet réel (liste->suiv) au dernier.
 * La sentinelle est ignorée lors de l'affichage.
 */
void Afficher(cellule *liste) {
    if (liste == NULL || liste->suiv == NULL) {
        printf("Le polygone ne contient aucun sommet réelle.\n");
        return;
    }

    printf("Contour (%d sommets) :\n", liste->som.x);
    int rang = 1;
    for (cellule *cour = liste->suiv; cour != NULL; cour = cour->suiv) {
        printf("  Sommet %d : (x = %d, y = %d)\n", rang, cour->som.x, cour->som.y);
        rang++;
    }
}



/*
 * Libération totale de la liste (sommets + sentinelle) pour éviter toute fuite mémoire.
 */
void detruirePolygone(cellule **liste) {
    if (liste == NULL || *liste == NULL) {
        return;
    }

    cellule *cour = *liste;
    while (cour != NULL) {
        cellule *suivant = cour->suiv;
        free(cour);
        cour = suivant;
    }
    *liste = NULL;
}
