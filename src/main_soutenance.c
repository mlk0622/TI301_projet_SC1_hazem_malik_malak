#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arbre.h"
#include "arbres_utils.h"
#include "croissance.h"
#include "croissance_step.h"
#include "sauver_arbre.h"
#include "arbre_foret.h"
#include "croissance_lumiere.h"
#include "foret.h"
#include "sauver_foret.h"
#include "campagne.h"
#include "statistiques.h"
#include "dessin.h"

void clearBuds(t_arbre_step * a);

void computeExtension(t_rameau * pied, float * xmin, float * xmax);

int main(void)
{
#if 0
    {
        puts("1 - Pousse d'un arbre en pleine lumiere");
        int graine = 5;
        int saisons = 3;
        t_arbre a = createTree(0, 1, graine);
        growTree(&a, saisons);
        printf("Graine %d, %d saisons : %d rameaux\n", graine, saisons, a.nb_rameaux);
        puts("References graine/saisons : 5/3 -> 10 ; 3/8 -> 38 ; 4/30 -> 5518 rameaux.");
        drawSvg(a.pied, "../output/soutenance/arbre.svg");
        animateSvg(a.pied, "../output/soutenance/arbre_animation.svg", 0.6);
        puts("Dessins : output/soutenance/arbre.svg et arbre_animation.svg");
        freeBranches(a.pied);
    }
#endif

#if 0
    {
        puts("2 - Sauvegarde et relecture d'un arbre");
        int graine = 3;
        int saisons = 8;
        char fichier[] = "../output/soutenance/arbre.txt";
        t_arbre a = createTree(0, 1, graine);
        growTree(&a, saisons);
        saveTree(a, fichier);
        t_arbre relu = readTree(fichier);
        printf("Rameaux avant sauvegarde : %d ; apres relecture : %d\n",
               a.nb_rameaux, relu.nb_rameaux);
        printf("Cime avant : %.3f ; apres : %.3f\n", computeTop(a.pied), computeTop(relu.pied));
        puts("La sauvegarde arrondit les directions et longueurs a deux decimales.");
        drawSvg(relu.pied, "../output/soutenance/arbre_relu.svg");
        printf("Fichier : %s ; dessin : output/soutenance/arbre_relu.svg\n", fichier);
        freeBranches(a.pied);
        freeBranches(relu.pied);
    }
#endif

#if 1
    {
        puts("3 - Grilles d'occupation et de lumiere");
        const char *fichier = "../data/exemple1.txt";
        int E = 10;
        int HMAX = 8;
        double A = 0.5;
        t_foret f = createForest(1, E, HMAX, A, 20000);
        t_arbre a = readTree(fichier);
        addTreeToGrid(&f, a.pied);
        computeLight(&f);
        puts("Occupation, du haut vers le bas :");
        for (int r = f.HMAX - 1; r >= 0; r--)
        {
            printf("Rangee %d : ", r);
            for (int c = 0; c < f.C; c++) printf("%3d ", f.occupation[r][c]);
            printf("\n");
        }
        puts("Lumiere, du haut vers le bas :");
        for (int r = f.HMAX - 1; r >= 0; r--)
        {
            printf("Rangee %d : ", r);
            for (int c = 0; c < f.C; c++) printf("%.5f ", f.lumiere[r][c]);
            printf("\n");
        }
        printf("Lumiere a l'extremite du pied : %.5f\n", getLight(&f, a.pied));
        freeBranches(a.pied);
        freeForest(&f);
    }
#endif

    return EXIT_SUCCESS;
}
