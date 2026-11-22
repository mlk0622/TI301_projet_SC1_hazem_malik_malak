/* main_p3_etape3.c : partie 3, étape 3 — l'outil d'analyse, réglé par la ligne de commande (cible CMake p3_etape_3) (fichier fourni vide, à compléter)
   usage : p3_etape_3 fichier colonne [nombre_de_classes [fichier_svg]]
   exemple : p3_etape_3 output/C1_arbres.csv cime 24 output/C1_cime.svg */

#include "statistiques.h"
#include <stdio.h>
#include <stdlib.h>
#include "statistiques.h"

int main(int argc, char *argv[])
{
    if (argc < 3)
    {
        printf("Usage : %s <fichier.csv> <colonne> [nb_classes [fichier.svg]]\n", argv[0]);
        return 1;
    }

    const char *nom_fichier = argv[1];
    const char *colonne = argv[2];
    int nb_classes = (argc >= 4) ? atoi(argv[3]) : 20;
    const char *nom_svg = (argc >= 5) ? argv[4] : "output/histogramme.svg";

    if (nb_classes <= 0)
    {
        printf("Erreur : le nombre de classes doit etre strictement positif.\n");
        return 1;
    }

    int n = 0;
    double *v = readColumn(nom_fichier, colonne, &n);
    if (v == NULL)
    {
        return 1;
    }

    if (n <= 0)
    {
        printf("Aucune valeur lue dans la colonne %s de %s.\n", colonne, nom_fichier);
        free(v);
        return 1;
    }

    double min = 0.0, largeur = 0.0;
    int *effectifs = computeHistogram(v, n, nb_classes, &min, &largeur);

    displaySummary(v, n);
    printf("minimum %.4f, largeur d'une classe %.4f\n", min, largeur);
    displayHistogram(effectifs, nb_classes, min, largeur);
    histoToSVG(effectifs, nb_classes, min, largeur, colonne, nom_svg);
    printf("dessin : %s\n", nom_svg);

    free(effectifs);
    free(v);

    return 0;
}