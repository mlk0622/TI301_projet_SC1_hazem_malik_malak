//
// Created by flasque on 12/10/2026.
//
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "croissance.h"
#include "queue.h"

// prototypes des fonctions locales

float clampDirection(float);

// code des fonctions locales

float clampDirection(float dir)
{
    float res = dir;

    if (res < -80)
    {
        res = -80;
    }
    else if (res > 80)
    {
        res = 80;
    }

    return res;
}

// code des fonctions exportées

int canGrow(float probabilite)
{
    return (randomReal() < probabilite / 100.0);
}


int howManyBranches(float p1, float p2) {
    double u = randomReal();
    double seuil1 = p1/100.0;
    double seuil2 = (p1 + p2)/100.0;
    if (u < seuil1) {
        return 1;
    } else if (u < seuil2) {
        return 2;
    } else {
        return 3;
    }
}

void growBud(t_arbre *a, t_rameau *b, int n, int saison) {
    if (a == NULL || b == NULL || n <= 0) {
        return;
    }
    b->p_fils = malloc(n * sizeof(t_rameau *));
    b->nb_fils = n;
    for (int i = 0; i < n; i++) {
        float dir = 0.0f;
        if (i == 0) {
            dir = b->dir + randomBetween(-10.0f, 10.0f);
        } else {
            int cote = randomInt(2);
            float angle = randomBetween(30.0f, 60.0f);
            if (cote == 1) {
                dir = b->dir + angle;
            } else {
                dir = b->dir - angle;
            }
        }
        dir = clampDirection(dir);
        float lg = randomBetween(0.7f, 1.3f);
        b->p_fils[i] = growBranch(a, b, saison, dir, lg);
    }
    b->etat = BOIS;
}


void growTree(t_arbre *arbre, int nb_saisons) {
    if (arbre == NULL || arbre->pied == NULL || nb_saisons <= 0) {
        return;
    }

    t_queue f = createEmptyQueue();
    enqueue(&f, arbre->pied);

    for (int s = 1; s <= nb_saisons; s++) {
        t_queue g = createEmptyQueue();
        while (!isEmptyQueue(f)) {
            t_rameau *b = dequeue(&f);
            if (canGrow(95.0f)) {
                int n = howManyBranches(70.0f, 25.0f);
                growBud(arbre, b, n, s);
                for (int i = 0; i < b->nb_fils; i++) {
                    enqueue(&g, b->p_fils[i]);
                }
            } else {
                enqueue(&g, b);
            }
        }
        f = g;
    }

    while (!isEmptyQueue(f)) {
        dequeue(&f);
    }
}