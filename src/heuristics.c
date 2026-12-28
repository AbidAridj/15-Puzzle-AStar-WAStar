#include <stdlib.h>
#include "heuristics.h"

/* But : la tuile v (1..15) est en ligne (v-1)/4, colonne (v-1)%4 */

/* h1 : nombre de tuiles mal placees */
double h_mal_places(conf m)
{
    int nb = 0;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (m[i][j] != 0 && m[i][j] != i * 4 + j + 1)
                nb++;
    return nb;
}

/* h2 : somme des distances de Manhattan */
double h_manhattan(conf m)
{
    int somme = 0;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++) {
            int v = m[i][j];
            if (v != 0)
                somme += abs(i - (v - 1) / 4) + abs(j - (v - 1) % 4);
        }
    return somme;
}

/* Nombre de tuiles a sortir d'une ligne pour supprimer tous les conflits.
   pos[k] = colonne (ou ligne) cible de la k-ieme tuile, -1 si elle
   n'appartient pas a cette ligne. On cherche la plus longue suite croissante. */
static int tuiles_a_sortir(const int pos[4])
{
    int lg[4] = {0}, total = 0, max = 0;
    for (int i = 0; i < 4; i++) {
        if (pos[i] < 0) continue;
        total++;
        lg[i] = 1;
        for (int j = 0; j < i; j++)
            if (pos[j] >= 0 && pos[j] < pos[i] && lg[j] + 1 > lg[i])
                lg[i] = lg[j] + 1;
        if (lg[i] > max) max = lg[i];
    }
    return total - max;
}

/* h3 : Manhattan + 2 coups par tuile a sortir (reste admissible) */
double h_conflits(conf m)
{
    int extra = 0;
    for (int a = 0; a < 4; a++) {
        int lig[4], col[4];
        for (int b = 0; b < 4; b++) {
            int v = m[a][b];   /* ligne a */
            int w = m[b][a];   /* colonne a */
            lig[b] = (v != 0 && (v - 1) / 4 == a) ? (v - 1) % 4 : -1;
            col[b] = (w != 0 && (w - 1) % 4 == a) ? (w - 1) / 4 : -1;
        }
        extra += 2 * (tuiles_a_sortir(lig) + tuiles_a_sortir(col));
    }
    return h_manhattan(m) + extra;
}
