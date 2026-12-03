#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "graph.h"


/*
 * Formate une taille mémoire en octets sous une forme lisible (octets, Ko ou Mo)
 * pour l'affichage du tableau récapitulatif de complexité spatiale.
 */
static void formaterTailleMemoire(unsigned long long octets, char *buffer, size_t tailleBuffer) {
    if (octets >= 1000000ULL) {
        snprintf(buffer, tailleBuffer, "%7.2f Mo", (double)octets / 1000000.0);
    } else if (octets >= 1000ULL) {
        snprintf(buffer, tailleBuffer, "%7.2f Ko", (double)octets / 1000.0);
    } else {
        snprintf(buffer, tailleBuffer, "%4llu octets", octets);
    }
}



/*
 * Mesure précisément le temps CPU moyen (en millisecondes) et récupère le
 * compteur d'instructions élémentaires (IC) d'une exécution de welshPowellSilent.
 * Pour les petites tailles (N = 10, N = 100) où une exécution unique est plus
 * brève qu'un tick d'horloge, l'appel est répété jusqu'à atteindre un seuil
 * mesurable puis moyenné.
 */
static double mesurerPerformanceWelshPowell(Graph *g, unsigned long long *outIC) {
    int nbIterations = 0;
    unsigned long long ic = 0ULL;
    clock_t debut = clock();
    clock_t seuilTicks = CLOCKS_PER_SEC / 20;

    do {
        ic = welshPowellSilent(g);
        nbIterations++;
    } while ((clock() - debut) < seuilTicks && nbIterations < 1000);

    clock_t fin = clock();
    if (outIC != NULL) {
        *outIC = ic;
    }

    double tempsTotalMs = 1000.0 * (double)(fin - debut) / (double)CLOCKS_PER_SEC;
    return tempsTotalMs / (double)nbIterations;
}



/* ============================================================================
 * ÉTUDE MULTI-ÉCHELLE (N = 10, 100, 1 000, 10 000) : TEMPS ET MÉMOIRE
 * ============================================================================
 * Évalue la complexité spatiale et temporelle de Welsh-Powell par matrice
 * d'adjacence sur des graphes aléatoires d'Erdős-Rényi G(N, p = 0.10) lorsque
 * N croît par ordre de grandeur logarithmique (facteur x10 à chaque palier :
 * 10^1, 10^2, 10^3, 10^4) :
 *   - Complexité spatiale : S(N) = 4 * (N^2 + 2N) octets -> multipliée par ~100
 *     (10^2) à chaque fois que N est multiplié par 10 (O(N^2)).
 *   - Complexité temporelle : T(N, k) = O(k * N^2) -> multipliée par un
 *     facteur >> 100 à chaque palier (loi polynomiale et non logarithmique).
 */
static void testerBenchmarkLogarithmique(void) {
    printf("==========================================================================================\n");
    printf("BENCHMARK MULTI-ECHELLE SUR GRAPHES D'ERDOS-RENYI G(N, p=0.10) : TEMPS & MEMOIRE\n");
    printf("==========================================================================================\n");

    const int tailles[] = {10, 100, 1000, 10000};
    const int nbTailles = 4;

    FILE *csv = fopen("complexite_tp4.csv", "w");
    if (csv != NULL) {
        fprintf(csv, "N,log10_N,Cases_Allouees,Memoire_Octets,Ratio_Memoire,"
                     "IC_Erdos,Temps_Erdos_ms,Ratio_Temps,Couleurs_k\n");
    }

    printf("%-6s | %-12s | %-20s | %-14s | %-20s | %-4s\n",
           "Taille", "Cases (int)", "Memoire S(N)", "Operations", "Temps CPU T(N)", "Coul");
    printf("%-6s | %-12s | %-20s | %-14s | %-20s | %-4s\n",
           "  N   ", "  N^2 + 2N  ", "Taille   [Ratio x10]", "     IC       ", "Temps(ms)[Ratio x10]", " k  ");
    printf("-------+--------------+----------------------+----------------+----------------------+------\n");

    double prevOctets = 0.0;
    double prevMsErdos = 0.0;

    srand(42U); /* Graine fixe pour la reproductibilité des graphes d'Erdős-Rényi */

    for (int idx = 0; idx < nbTailles; idx++) {
        int n = tailles[idx];

        /* 1. Calcul exact de la complexité spatiale pour l'ordre N */
        unsigned long long casesAllouees = computeGraphMemoryCells(n);
        unsigned long long memoireOctets = computeGraphMemoryBytes(n);

        char tailleHumaine[24];
        formaterTailleMemoire(memoireOctets, tailleHumaine, sizeof(tailleHumaine));

        /* 2. Génération du graphe aléatoire d'Erdős-Rényi G(N, p = 0.10) */
        Graph *gErdos = createGraph(n);
        if (gErdos == NULL) {
            if (csv != NULL) {
                fclose(csv);
            }
            return;
        }
        generateRandomGraphErdosRenyi(gErdos, 0.10);

        /* 3. Mesure du nombre d'opérations (IC) et du temps CPU */
        unsigned long long icErdos = 0ULL;
        double msErdos = mesurerPerformanceWelshPowell(gErdos, &icErdos);
        int kErdos = countUsedColors(gErdos);
        freeGraph(gErdos);

        char ratioMemStr[16] = "   -   ";
        char ratioTempsStr[16] = "   -   ";
        double ratioMem = 0.0;
        double ratioTemps = 0.0;

        if (prevOctets > 0.0) {
            ratioMem = (double)memoireOctets / prevOctets;
            snprintf(ratioMemStr, sizeof(ratioMemStr), "x%5.1f", ratioMem);
        }
        if (prevMsErdos > 0.0) {
            ratioTemps = msErdos / prevMsErdos;
            snprintf(ratioTempsStr, sizeof(ratioTempsStr), "x%6.1f", ratioTemps);
        }

        printf("%6d | %12llu | %-10s [%7s] | %14llu | %9.3f ms [%7s] | %4d\n",
               n, casesAllouees, tailleHumaine, ratioMemStr,
               icErdos, msErdos, ratioTempsStr, kErdos);

        if (csv != NULL) {
            fprintf(csv, "%d,%d,%llu,%llu,%.2f,%llu,%.4f,%.2f,%d\n",
                    n, idx + 1, casesAllouees, memoireOctets, ratioMem,
                    icErdos, msErdos, ratioTemps, kErdos);
        }

        prevOctets = (double)memoireOctets;
        prevMsErdos = msErdos;
    }

    if (csv != NULL) {
        fclose(csv);
        printf("\n==> Donnees exportees dans : complexite_tp4.csv\n");
    }

    printf("==> Conclusion : Lorsque N est multiplie par 10, l'empreinte memoire est\n");
    printf("    multipliee par ~100 (10^2, atteignant 400.08 Mo pour N = 10 000) et le\n");
    printf("    temps CPU par un facteur largement superieur a 100.\n");
    printf("    Les complexites spatiale et temporelle sont donc POLYNOMIALES en N.\n\n");
}



/*
 * Exécution isolée sur une taille N passée en ligne de commande afin de
 * permettre la mesure directe par la commande système UNIX :
 *     time ./tp4 --taille 10000
 */
static void testerTailleUnique(int n) {
    if (n <= 0) {
        fprintf(stderr, "Erreur : la taille N doit etre strictement positive.\n");
        return;
    }

    printf("Generation et coloration d'un graphe d'Erdos-Renyi G(N=%d, p=0.10)...\n", n);
    srand(42U);

    Graph *g = createGraph(n);
    if (g == NULL) {
        return;
    }

    generateRandomGraphErdosRenyi(g, 0.10);

    clock_t debut = clock();
    unsigned long long ic = welshPowellSilent(g);
    clock_t fin = clock();

    double ms = 1000.0 * (double)(fin - debut) / (double)CLOCKS_PER_SEC;
    unsigned long long cases = computeGraphMemoryCells(n);
    unsigned long long octets = computeGraphMemoryBytes(n);

    char tailleHumaine[24];
    formaterTailleMemoire(octets, tailleHumaine, sizeof(tailleHumaine));

    printf("  -> Ordre N               : %d sommets\n", n);
    printf("  -> Cases allouees (int)  : %llu cases (N^2 + 2N)\n", cases);
    printf("  -> Empreinte memoire     : %llu octets (%s)\n", octets, tailleHumaine);
    printf("  -> Couleurs utilisees (k): %d\n", countUsedColors(g));
    printf("  -> Operations (IC)       : %llu\n", ic);
    printf("  -> Temps CPU welshPowell : %.3f ms\n", ms);

    freeGraph(g);
}



/*
 * Point d'entrée principal gérant les options en ligne de commande.
 */
int main(int argc, char *argv[]) {
    if (argc == 1 || strcmp(argv[1], "--benchmark") == 0) {
        testerBenchmarkLogarithmique();
        return EXIT_SUCCESS;
    }

    if (strcmp(argv[1], "--taille") == 0 && argc >= 3) {
        int n = atoi(argv[2]);
        testerTailleUnique(n);
    } else {
        fprintf(stderr,
                "Usage : %s [--benchmark | --taille <N>]\n",
                argv[0]);
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
