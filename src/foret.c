/* foret.c : partie 2, étapes 4 à 6 — la forêt, ses grilles d'occupation et de lumière, sa pousse (code fourni, à compléter) */

#include <math.h>
#include "foret.h"

#include <stdlib.h>

#include "alea.h"
#include "arbre_foret.h"

/* ---------------------------------------------------------------- code fourni */

int columnOf(t_foret *f, float x)
{
    // en C, -1 % 12 vaut -1 : on ramène le reste entre 0 et C - 1
    int c = (int) floorf(x) % f->C;

    if (c < 0)
    {
        c += f->C;
    }

    return c;
}

int rowOf(t_foret *f, float y)
{
    int r = (int) floorf(y);

    if (r >= f->HMAX)
    {
        r = f->HMAX - 1;
    }
    else if (r < 0)
    {
        r = 0;      // ne se produit pas (un fils est toujours plus haut que son parent) : simple précaution
    }

    return r;
}
/* ---------------------------------------------------------------- à compléter : vos fonctions, à partir d'ici */

t_foret createForest(int K, int E, int HMAX, float A, int P_max) {
    t_foret f;
    f.K = K; f.E = E; f.C = K * E; f.HMAX = HMAX; f.A = A; f.P_max = P_max;
    f.seed = 0; f.saison = 0;
    f.arbres = (t_arbre_foret *)malloc(K * sizeof(t_arbre_foret));
    f.occupation = (int **)malloc(HMAX * sizeof(int *));
    f.lumiere = (double **)malloc(HMAX * sizeof(double *));
    for (int r = 0; r < HMAX; r++) {
        f.occupation[r] = (int *)calloc(f.C, sizeof(int));
        f.lumiere[r] = (double *)malloc(f.C * sizeof(double));
        for (int c = 0; c < f.C; c++) f.lumiere[r][c] = 1.0;
    }
    return f;
}

void freeForest(t_foret *f) {
    if (f == NULL) return;
    if (f->arbres != NULL) {
        for (int i = 0; i < f->K; i++) freeForestTree(&(f->arbres[i]));
        free(f->arbres);
    }
    if (f->occupation != NULL) {
        for (int r = 0; r < f->HMAX; r++) free(f->occupation[r]);
        free(f->occupation);
    }
    if (f->lumiere != NULL) {
        for (int r = 0; r < f->HMAX; r++) free(f->lumiere[r]);
        free(f->lumiere);
    }
}

void addBranchToGrid(t_foret *f, t_rameau *r) {
    if (f == NULL || r == NULL) return;
    f->occupation[rowOf(f, r->y)][columnOf(f, r->x)]++;
}

void addTreeToGrid(t_foret *f, t_rameau *r) {
    if (f == NULL || r == NULL) return;
    addBranchToGrid(f, r);
    for (int i = 0; i < r->nb_fils; i++) addTreeToGrid(f, r->p_fils[i]);
}

float computeTop(t_rameau *r) {
    if (r == NULL) return 0.0f;
    float ymax = r->y;
    for (int i = 0; i < r->nb_fils; i++) {
        float y = computeTop(r->p_fils[i]);
        if (y > ymax) ymax = y;
    }
    return ymax;
}

void plantForest(t_foret *f, int seed, int identique) {
    if (f == NULL) return;
    f->seed = seed;
    f->saison = 0;
    for (int i = 0; i < f->K; i++) {
        float x = (float)i * (float)f->E + ((float)f->E / 2.0f);
        f->arbres[i] = createForestTree(i, x, 1.0f, seed);
    }
    randomInit((uint64_t)seed);
    for (int i = 0; i < f->K; i++) {
        if (!identique) {
            float y = (float)randomBetween(0.5, 1.5);
            f->arbres[i].step.arbre.pied->y = y;
            f->arbres[i].step.arbre.pied->longueur = y;
            f->arbres[i].cime = y;
        }
        addBranchToGrid(f, f->arbres[i].step.arbre.pied);
    }
}

void computeLight(t_foret *f) {
    if (f == NULL) return;
    for (int c = 0; c < f->C; c++) {
        double current_light = 1.0;
        for (int r = f->HMAX - 1; r >= 0; r--) {
            f->lumiere[r][c] = current_light;
            int n = f->occupation[r][c];
            for (int k = 0; k < n; k++) current_light *= (1.0 - f->A);
        }
    }
}

double getLight(t_foret *f, t_rameau *r) {
    if (f == NULL || r == NULL) return 1.0;
    return f->lumiere[rowOf(f, r->y)][columnOf(f, r->x)];
}