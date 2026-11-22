/* arbre_foret.h : partie 2, étapes 1 et 3 — l'arbre de la forêt, ses mesures et sa pousse à la lumière (fichier fourni vide, à compléter) */

#ifndef FORET_ARBRE_FORET_H
#define FORET_ARBRE_FORET_H

#include "arbre.h"
#include "croissance_step.h"

typedef struct s_arbre_foret {
    t_arbre_step step;  // l'arbre, sa file de bourgeons et sa saison (partie 1, étape 3)
    int id;             // numéro de l'arbre dans la fo^ret
    int hauteur;        // génération maximale de ses rameaux
    float cime;         // altitude maximale des extrémités de ses rameaux
    float xmin, xmax;   // positions x minimale et maximale des extrémités de ses rameaux
    int nb_bourgeons;   // nombre de bourgeons (le nombre d'éléments de la file)
    int tronque;        // 1 si l'arbre a atteint P_max rameaux : il ne pousse plus
    int saison;         // saison courante de l'arbre
} t_arbre_foret;

//Fonctions récursives de mesure

/***
 * @brief compte le nombre total de rameaux dans le sous-arbre de racine r
 * @param r : racine du sous-arbre
 * @return le nombre de rameaux
 */
int countBranches(t_rameau *r);

/***
 * @brief calcule la génération maximale (hauteur) dans le sous-arbre de r
 * @param r : racine du sous-arbre
 * @return la génération maximale
 */
int computeHeight(t_rameau *r);

/***
 * @brief calcule l'altitude maximale (cime) dans le sous-arbre de r
 * @param r : racine du sous-arbre
 * @return la valeur maximale de y
 */
float computeTop(t_rameau *r);

/***
 * @brief calcule l'abscisse minimale des extrémités du sous-arbre de r
 * @param r : racine du sous-arbre
 * @return la valeur minimale de x
 */
float computeXMin(t_rameau *r);

/***
 * @brief calcule l'abscisse maximale des extrémités du sous-arbre de r
 * @param r : racine du sous-arbre
 * @return la valeur maximale de x
 */
float computeXMax(t_rameau *r);

/***
 * @brief compte le nombre de bourgeons (feuilles sans fils) dans le sous-arbre de r
 * @param r : racine du sous-arbre
 * @return le nombre de bourgeons
 */
int countBuds(t_rameau *r);

/***
 * @brief libère récursivement tous les rameaux du sous-arbre de r
 * @param r : racine du sous-arbre à libérer
 */
void freeBranches(t_rameau *r);

//Créer et liberer un arbre de la forêt

/***
 * @brief crée un arbre de la forêt avec ses mesures initialisées
 * @param id : numéro de l'arbre dans la forêt
 * @param x : position x du pied
 * @param y : altitude du pied
 * @param seed : graine aléatoire
 * @return l'arbre créé
 */
t_arbre_foret createForestTree(int id, float x, float y, int seed);

/***
 * @brief libère la file de bourgeons et tous les rameaux d'un arbre de la forêt
 * @param a : arbre à libérer
 */
void freeForestTree(t_arbre_foret *a);

/***
 * @brief fait pousser un arbre d'une saison avec une lumière donnée et met à jour ses mesures
 * @param a : arbre de la forêt
 * @param lumiere : lumière reçue entre 0 et 1
 */
void growSeason(t_arbre_foret *a, double lumiere);
#endif //FORET_ARBRE_FORET_H
