#ifndef FICHIERS_FOURNIS_CROISSANCE_STEP_H
#define FICHIERS_FOURNIS_CROISSANCE_STEP_H

#include "arbre.h"
#include "queue.h"

typedef struct s_arbre_step
{
    t_arbre arbre;
    t_queue queue;
} t_arbre_step;

t_arbre_step createTreeStep(float x, float y, int seed);
void growTreeStep(t_arbre_step *p_arbre_step, int saison);

#endif //FICHIERS_FOURNIS_CROISSANCE_STEP_H