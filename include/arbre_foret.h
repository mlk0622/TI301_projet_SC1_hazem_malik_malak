/* arbre_foret.h : partie 2, étapes 1 et 3 — l'arbre de la forêt, ses mesures et sa pousse à la lumière (fichier fourni vide, à compléter) */

#ifndef FORET_ARBRE_FORET_H
#define FORET_ARBRE_FORET_H

#include "arbre.h"
#include "croissance_step.h"

typedef struct s_arbre_step {
    t_arbre_step step;  // l'arbre, sa file de bourgeons et sa saison (partie 1, étape 3)
    int id;             // numéro de l'arbre dans la fo^ret
    int hauteur;        // génération maximale de ses rameaux
    float cime;         // altitude maximale des extrémités de ses rameaux
    float xmin, xmax;   // positions x minimale et maximale des extrémités de ses rameaux
    int nb_bourgeons;   // nombre de bourgeons (le nombre d'éléments de la file)
    int tronque;        // 1 si l'arbre a atteint P_max rameaux : il ne pousse plus
} t_arbre_foret;

//Fonctions récursives de mesure
int countBranches(t_rameau *r);
int computeHeight(t_rameau *r);
float computeTop(t_rameau *r);
float computeXMin(t_rameau *r);
float computeXMax(t_rameau *r);
int countBuds(t_rameau *r);
void freeBranches(t_rameau *r);

//Créer et liberer un arbre de la forêt
t_arbre_foret createForestTree(int id, float x, float y, int seed);
void freeForestTree(t_arbre_foret *a);
int howManyBranchesInLight(double lumiere);
void growSeason(t_arbre_foret *a, double lumiere);
void computeLight(t_foret *f);
double getLight(t_foret *f, t_rameau *r);
#endif //FORET_ARBRE_FORET_H
