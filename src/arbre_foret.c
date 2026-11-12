/* arbre_foret.c : partie 2, étapes 1 et 3 — l'arbre de la forêt, ses mesures et sa pousse à la lumière (fichier fourni vide, à compléter) */

#include "arbre_foret.h"
#include "arbre.h"
#include "croissance_lumiere.h"
#include "croissance.h"
#include "alea.h"
#include <stdlib.h>

int countBranches(t_rameau *r) {
    if (r == NULL) return 0;
    int total = 1;
    for (int i = 0; i < r->nb_fils; i++) {
        total += countBranches(r->p_fils[i]);
    }
    return total;
}

int computeHeight(t_rameau *r)
{
    if (r == NULL)
    {
        return 0;
    }

    int max_gen = r->gen;

    for (int i = 0; i < r->nb_fils; i++)
    {
        int h = computeHeight(r->p_fils[i]);
        if (h > max_gen)
        {
            max_gen = h;
        }
    }

    return max_gen;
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

float computeXMin(t_rameau *r) {
    if (r == NULL) return 0.0f;
    float min_x = r->x;
    for (int i = 0; i < r->nb_fils; i++) {
        float x = computeXMin(r->p_fils[i]);
        if (x < min_x) min_x = x;
    }
    return min_x;
}

float computeXMax(t_rameau *r) {
    if (r == NULL) return 0.0f;
    float max_x = r->x;
    for (int i = 0; i < r->nb_fils; i++) {
        float x = computeXMax(r->p_fils[i]);
        if (x > max_x) max_x = x;
    }
    return max_x;
}

int countBuds(t_rameau *r) {
    if (r == NULL) return 0;
    if (r->nb_fils == 0) return 1;
    int total = 0;
    for (int i = 0; i < r->nb_fils; i++) {
        total += countBuds(r->p_fils[i]);
    }
    return total;
}

void freeBranches(t_rameau *r) {
    if (r == NULL) return;
    for (int i = 0; i < r->nb_fils; i++) {
        freeBranches(r->p_fils[i]);
    }
    if (r->p_fils != NULL) {
        free(r->p_fils);
    }
    free(r);
}

t_arbre_foret createForestTree(int id, float x, float y, int seed) {
    t_arbre_foret a;
    a.id = id;
    a.step = createTreeStep(x, y, seed);
    a.hauteur = 0;
    a.cime = y;
    a.xmin = x;
    a.xmax = x;
    a.nb_bourgeons = 1;
    a.tronque = 0;
    a.saison = 0;
    return a;
}

void freeForestTree(t_arbre_foret *a) {
    if (a == NULL) return;
    while (!isEmptyQueue(a->step.queue)) {
        dequeue(&a->step.queue);
    }
    freeBranches(a->step.arbre.pied);
    a->step.arbre.pied = NULL;
}

void growSeason(t_arbre_foret *a, double lumiere) {
    if (a == NULL || a->tronque) return;
    t_queue g = createEmptyQueue();
    a->saison++;
    int saison = a->saison;

    while (!isEmptyQueue(a->step.queue)) {
        t_rameau *b = dequeue(&(a->step.queue));
        if (canGrowInLight(lumiere)) {
            int n = howManyBranchesInLight(lumiere);
            b->p_fils = (t_rameau **)malloc(n * sizeof(t_rameau *));
            b->nb_fils = (unsigned char)n;

            for (int i = 0; i < n; i++) {
                float dir;
                if (i == 0) {
                    dir = clampDirection((float)(b->dir + randomBetween(-10.0, 10.0)));
                } else {
                    int cote = randomInt(2);
                    double angle = randomBetween(30.0, 60.0);
                    dir = clampDirection((float)(cote == 0 ? b->dir - angle : b->dir + angle));
                }

                double u = randomBetween(0.7, 1.3);
                float lg = (float)((0.5 + 0.5 * lumiere) * u);

                t_rameau *fils = growBranch(&(a->step.arbre), b, saison, dir, lg);
                b->p_fils[i] = fils;

                if (fils->gen > a->hauteur) a->hauteur = fils->gen;
                if (fils->y > a->cime) a->cime = fils->y;
                if (fils->x < a->xmin) a->xmin = fils->x;
                if (fils->x > a->xmax) a->xmax = fils->x;

                enqueue(&g, fils);
            }
            b->etat = BOIS;
            a->nb_bourgeons += (n - 1);
        } else {
            enqueue(&g, b);
        }
    }
    a->step.queue = g;
}
