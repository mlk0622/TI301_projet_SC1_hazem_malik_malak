//
// Created by flasque on 14/10/2026.
//
#include <stdio.h>
#include <stdlib.h>

#include "croissance_step.h"
#include "croissance.h"

// code des fonctions exportées

t_arbre_step createTreeStep(float x, float y, int seed) {
    t_arbre a = createTree(x, y, seed);
    t_queue q = createEmptyQueue();
    enqueue(&q, a.pied);
    t_arbre_step step = {a, q};
    return step;
}

void growTreeStep(t_arbre_step *p_arbre_step, int saison) {
    if (p_arbre_step == NULL) {
        return;
    }

    t_queue g = createEmptyQueue();
    while (!isEmptyQueue(p_arbre_step->queue)) {
        t_rameau *b = dequeue(&(p_arbre_step->queue));
        if (canGrow(95.0f)) {
            int n = howManyBranches(70.0f, 25.0f);
            growBud(&(p_arbre_step->arbre), b, n, saison);
            for (int i = 0; i < b->nb_fils; i++) {
                enqueue(&g, b->p_fils[i]);
            }
        } else {
            enqueue(&g, b);
        }
    }
    p_arbre_step->queue = g;
}
