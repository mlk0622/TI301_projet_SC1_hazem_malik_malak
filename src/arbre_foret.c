/* arbre_foret.c : partie 2, étapes 1 et 3 — l'arbre de la forêt, ses mesures et sa pousse à la lumière (fichier fourni vide, à compléter) */

#include "arbre_foret.h"
#include "arbre.h"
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