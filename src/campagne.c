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


int runCampaign(t_campagne c)
{
    char nom_arbres[LONGUEUR_NOM + 16];
    char nom_forets[LONGUEUR_NOM + 16];
    FILE *f_arbres;
    FILE *f_forets;
    clock_t debut;

    sprintf(nom_arbres, "%s_arbres.csv", c.sortie);
    sprintf(nom_forets, "%s_forets.csv", c.sortie);

    f_arbres = fopen(nom_arbres, "wt");
    if (f_arbres == NULL)
    {
        perror(nom_arbres);
        return 0;
    }

    f_forets = fopen(nom_forets, "wt");
    if (f_forets == NULL)
    {
        perror(nom_forets);
        fclose(f_arbres);
        return 0;
    }

    debut = clock();

    // Ligne de commentaire (#) rappelant tous les réglages dans les deux fichiers
    fprintf(f_arbres, "# K=%d E=%d A=%.3f S=%d R=%d graine=%d identique=%d HMAX=%d P_max=%d\n",
            c.K, c.E, c.A, c.S, c.R, c.graine, c.identique, H_MAX, P_MAX);
    fprintf(f_forets, "# K=%d E=%d A=%.3f S=%d R=%d graine=%d identique=%d HMAX=%d P_max=%d\n",
            c.K, c.E, c.A, c.S, c.R, c.graine, c.identique, H_MAX, P_MAX);

    // Lignes d'en-tête CSV
    fprintf(f_arbres, "foret;arbre;rameaux;hauteur;cime;extension;tronque\n");
    fprintf(f_forets, "foret;rameaux;cime_moy;extension_moy\n");

    for (int r = 0; r < c.R; r++)
    {
        t_foret f = createForest(c.K, c.E, H_MAX, c.A, P_MAX);
        long total_rameaux = 0;
        double somme_cimes = 0.0;
        double somme_extensions = 0.0;

        plantForest(&f, c.graine + r, c.identique);
        simulateForest(&f, c.S);

        for (int k = 0; k < c.K; k++)
        {
            t_arbre_foret *a = &f.arbres[k];
            double extension = (double)(a->xmax - a->xmin);

            fprintf(f_arbres, "%d;%d;%d;%d;%.3f;%.3f;%d\n",
                    r, k, a->step.arbre.nb_rameaux, a->hauteur, a->cime, extension, a->tronque);

            total_rameaux += a->step.arbre.nb_rameaux;
            somme_cimes += a->cime;
            somme_extensions += extension;
        }

        double cime_moy = somme_cimes / c.K;
        double extension_moy = somme_extensions / c.K;

        fprintf(f_forets, "%d;%ld;%.4f;%.4f\n", r, total_rameaux, cime_moy, extension_moy);
        printf("Foret %d/%d (graine %d) : %ld rameaux, cime moy %.4f, extension moy %.4f\n",
               r + 1, c.R, c.graine + r, total_rameaux, cime_moy, extension_moy);

        freeForest(&f);
    }

    fclose(f_arbres);
    fclose(f_forets);

    double duree = (double)(clock() - debut) / CLOCKS_PER_SEC;
    printf("Duree totale : %.2f s\n", duree);

    return 1;
}