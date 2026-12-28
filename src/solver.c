#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "solver.h"
#include "min_heap.h"

static void *verifier(void *ptr)
{
    if (ptr == NULL) {
        fprintf(stderr, "Memoire insuffisante.\n");
        exit(EXIT_FAILURE);
    }
    return ptr;
}

/* ---------- File naive : insertion O(1), extraction O(n) ---------- */
typedef struct {
    struct noeud **tab;
    long size, capacity;
} Liste;

static void liste_inserer(Liste *l, struct noeud *x)
{
    if (l->size == l->capacity) {
        l->capacity = l->capacity ? l->capacity * 2 : 1024;
        l->tab = verifier(realloc(l->tab, l->capacity * sizeof *l->tab));
    }
    l->tab[l->size++] = x;
}

static struct noeud *liste_extraire(Liste *l)
{
    long min = 0;
    for (long i = 1; i < l->size; i++)
        if (l->tab[i]->cout < l->tab[min]->cout)
            min = i;
    struct noeud *x = l->tab[min];
    l->tab[min] = l->tab[--l->size];
    return x;
}

/* ---------- Table de hachage : meilleur noeud par configuration ---------- */
typedef struct {
    struct noeud **tab;
    size_t size, capacity;   /* capacity = puissance de 2 */
} Table;

/* Retourne la case de la configuration m (vide si absente) */
static struct noeud **table_case(Table *t, conf m)
{
    unsigned long long x = 1469598103934665603ULL;   /* FNV-1a */
    const char *octets = &m[0][0];
    for (int i = 0; i < 16; i++)
        x = (x ^ (unsigned char)octets[i]) * 1099511628211ULL;

    size_t i = (size_t)x & (t->capacity - 1);
    while (t->tab[i] != NULL && memcmp(t->tab[i]->m, m, sizeof(conf)) != 0)
        i = (i + 1) & (t->capacity - 1);
    return &t->tab[i];
}

static void table_agrandir(Table *t)
{
    Table n = { NULL, t->size, t->capacity * 2 };
    n.tab = verifier(calloc(n.capacity, sizeof *n.tab));
    for (size_t i = 0; i < t->capacity; i++)
        if (t->tab[i] != NULL)
            *table_case(&n, t->tab[i]->m) = t->tab[i];
    free(t->tab);
    *t = n;
}

/* ---------- Liste des noeuds alloues (pour liberer la memoire) ---------- */
static struct noeud *nouveau_noeud(Liste *tous)
{
    struct noeud *n = verifier(malloc(sizeof *n));
    liste_inserer(tous, n);
    return n;
}

/* ---------- A* / WA* ---------- */
Resultat resoudre(conf depart, Heuristique h, double p,
                  TypeQueue type, long max_explores)
{
    static const int di[4] = {-1, 1, 0, 0};
    static const int dj[4] = {0, 0, -1, 1};

    Resultat r = {0};
    MinHeap tas;
    Liste naive = {0}, tous = {0};
    Table vus = { NULL, 0, 1024 };
    clock_t debut = clock();

    vus.tab = verifier(calloc(vus.capacity, sizeof *vus.tab));
    heap_init(&tas, 1024);

    struct noeud *rac = nouveau_noeud(&tous);
    memcpy(rac->m, depart, sizeof(conf));
    rac->g = 0;
    rac->h = (int)h(rac->m);
    rac->cout = p * rac->h;
    rac->pere = NULL;
    *table_case(&vus, rac->m) = rac;
    vus.size = 1;

    if (type == FILE_TAS) heap_insert(&tas, rac);
    else liste_inserer(&naive, rac);
    r.generes = 1;
    r.frontiere_max = 1;

    while (r.explores < max_explores) {
        long taille = (type == FILE_TAS) ? tas.size : naive.size;
        if (taille == 0) break;

        struct noeud *e = (type == FILE_TAS) ? heap_extract_min(&tas)
                                             : liste_extraire(&naive);

        /* noeud perime : un chemin plus court vers cet etat a ete trouve */
        if (*table_case(&vus, e->m) != e) continue;

        if (h_mal_places(e->m) == 0) {
            r.trouve = 1;
            r.cout = e->g;
            break;
        }
        r.explores++;

        int iv = 0, jv = 0;
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                if (e->m[i][j] == 0) { iv = i; jv = j; }

        for (int d = 0; d < 4; d++) {
            int i = iv + di[d], j = jv + dj[d];
            if (i < 0 || i > 3 || j < 0 || j > 3) continue;

            conf m;
            memcpy(m, e->m, sizeof(conf));
            m[iv][jv] = m[i][j];
            m[i][j] = 0;

            if ((vus.size + 1) * 2 > vus.capacity) table_agrandir(&vus);
            struct noeud **c = table_case(&vus, m);
            if (*c != NULL && (*c)->g <= e->g + 1) continue;
            if (*c == NULL) vus.size++;

            struct noeud *v = nouveau_noeud(&tous);
            memcpy(v->m, m, sizeof(conf));
            v->g = e->g + 1;
            v->h = (int)h(v->m);
            v->cout = v->g + p * v->h;
            v->pere = e;
            *c = v;

            if (type == FILE_TAS) heap_insert(&tas, v);
            else liste_inserer(&naive, v);
            r.generes++;

            taille = (type == FILE_TAS) ? tas.size : naive.size;
            if (taille > r.frontiere_max) r.frontiere_max = taille;
        }
    }

    r.temps = (double)(clock() - debut) / CLOCKS_PER_SEC;

    for (long i = 0; i < tous.size; i++) free(tous.tab[i]);
    free(tous.tab);
    free(naive.tab);
    free(vus.tab);
    heap_free(&tas);
    return r;
}
