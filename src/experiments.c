#include <stdio.h>
#include "solver.h"

#define LIMITE      2000000L  /* noeuds explores max par essai */
#define LIMITE_NAIF 150000L   /* au-dela, la file naive est trop lente */

typedef struct { const char *nom; conf m; } Instance;

static Instance inst[] = {
    {"init1", {{2,6,10,4}, {9,0,3,8},   {1,5,7,12},   {13,14,11,15}}},
    {"init2", {{9,0,6,10}, {3,2,12,4},  {1,5,8,7},    {13,14,11,15}}},
    {"C80",   {{3,4,14,12},{1,2,7,0},   {5,9,13,15},  {6,8,10,11}}},
    {"C50",   {{9,5,1,7},  {15,3,2,12}, {0,11,4,6},   {13,8,14,10}}},
    {"C60",   {{4,1,3,11}, {6,7,12,8},  {10,9,0,15},  {2,5,13,14}}},
};
#define NB_INST (int)(sizeof inst / sizeof inst[0])

static FILE *csv;

static Resultat essai(const char *test, Instance *in, const char *nom_h,
                      Heuristique h, double p, TypeQueue type, long limite)
{
    Resultat r = resoudre(in->m, h, p, type, limite);
    const char *file = type == FILE_TAS ? "tas" : "naive";
    const char *statut = r.trouve ? "ok" : "limite";
    int cout = r.trouve ? r.cout : -1;

    printf("%-6s %-10s p=%.1f %-5s %-6s cout=%3d explores=%8ld "
           "generes=%8ld frontiere=%8ld temps=%.3fs\n",
           in->nom, nom_h, p, file, statut, cout,
           r.explores, r.generes, r.frontiere_max, r.temps);
    fprintf(csv, "%s,%s,%s,%.1f,%s,%s,%d,%ld,%ld,%ld,%.3f\n",
            test, in->nom, nom_h, p, file, statut, cout,
            r.explores, r.generes, r.frontiere_max, r.temps);
    fflush(stdout);
    return r;
}

int main(void)
{
    csv = fopen("results/results.csv", "w");
    if (csv == NULL) {
        printf("Creer d'abord le dossier results/ (lancer depuis la racine).\n");
        return 1;
    }
    fprintf(csv, "test,instance,heuristique,p,file,statut,cout,"
                 "explores,generes,frontiere_max,temps_s\n");

    printf("\n=== 1) Influence du tas (h = conflits, p = 1) ===\n");
    for (int i = 0; i < NB_INST; i++) {
        Resultat r = essai("tas", &inst[i], "conflits", h_conflits, 1.0,
                           FILE_TAS, LIMITE);
        if (r.explores <= LIMITE_NAIF)
            essai("tas", &inst[i], "conflits", h_conflits, 1.0,
                  FILE_NAIVE, 2 * LIMITE_NAIF);
    }

    printf("\n=== 2) Influence de l'heuristique (tas, p = 1) ===\n");
    for (int i = 0; i < NB_INST; i++) {
        essai("heuristique", &inst[i], "mal_places", h_mal_places, 1.0,
              FILE_TAS, LIMITE);
        essai("heuristique", &inst[i], "manhattan", h_manhattan, 1.0,
              FILE_TAS, LIMITE);
        essai("heuristique", &inst[i], "conflits", h_conflits, 1.0,
              FILE_TAS, LIMITE);
    }

    printf("\n=== 3) Influence de p pour WA* (tas, Manhattan) ===\n");
    double ps[] = {1.0, 1.2, 1.5, 2.0, 3.0, 5.0};
    for (int i = 0; i < NB_INST; i++)
        for (int k = 0; k < 6; k++)
            essai("wastar", &inst[i], "manhattan", h_manhattan, ps[k],
                  FILE_TAS, LIMITE);

    fclose(csv);
    printf("\nResultats enregistres dans results/results.csv\n");
    return 0;
}
