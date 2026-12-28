#ifndef HEURISTICS_H
#define HEURISTICS_H

#include "node.h"

typedef double (*Heuristique)(conf m);

double h_mal_places(conf m);
double h_manhattan(conf m);
double h_conflits(conf m);   /* Manhattan + conflits lineaires */

#endif
