#ifndef SOLVER_H
#define SOLVER_H

#include "heuristics.h"

typedef enum { FILE_NAIVE, FILE_TAS } TypeQueue;

typedef struct {
    int trouve;         /* 1 si solution trouvee, 0 si limite atteinte */
    int cout;           /* longueur de la solution */
    long explores;      /* noeuds developpes */
    long generes;       /* noeuds inseres dans la frontiere */
    long frontiere_max; /* taille max de la frontiere */
    double temps;       /* secondes */
} Resultat;

/* p = 1 : A*  ;  p > 1 : WA* */
Resultat resoudre(conf depart, Heuristique h, double p,
                  TypeQueue type, long max_explores);

#endif
