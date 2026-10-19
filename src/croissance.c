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
        float lg = 0.0f;
        if (i == 0) {
            dir = b->dir + randomBetween(-10, 10);
            lg = randomBetween(0.7, 1.3);
        } else {
            int cote = randomInt(2);
            float angle = randomBetween(30, 60);
            lg = randomBetween(0.7, 1.3);

            if (cote == 0) {
                dir = b->dir - angle;
            } else {
                dir = b->dir + angle;
            }
        }
        dir = clampDirection(dir);
        b->p_fils[i] = growBranch(a, b, dir, lg, saison);
    }
    b->etat = BOIS;
}


void growTree(t_arbre *arbre, int nb_saisons) {

}