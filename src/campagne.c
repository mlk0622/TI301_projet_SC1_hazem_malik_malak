/* campagne.c : partie 3, étape 1 — une campagne de simulations : R forêts, mesures écrites dans deux fichiers CSV (fichier fourni vide, à compléter) */
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "campagne.h"
#include "foret.h"

t_campagne createCampaign(void)
{
    t_campagne c;

    c.K = 50;
    c.E = 3;
    c.S = 120;
    c.A = 0.25;
    c.R = 1;
    c.graine = 1;
    c.identique = 0;
    strcpy(c.sortie, "output/campagne");

    return c;
}
