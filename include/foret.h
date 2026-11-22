/* foret.h : partie 2, étapes 4 à 6 — la forêt, ses grilles d'occupation et de lumière, sa pousse (code fourni, à compléter) */

#ifndef FORET_FORET_H
#define FORET_FORET_H

#include "arbre.h"
#include "arbre_foret.h"

/* ---------------------------------------------------------------- à compléter : la structure t_foret, ici, avant le code fourni */

typedef struct s_foret {
    int K, E, C, HMAX;
    double A;
    int P_max, seed, saison;
    t_arbre_foret *arbres;
    int **occupation;
    double **lumiere;
} t_foret;

/* ---------------------------------------------------------------- code fourni (ne compile qu'une fois t_foret écrite) */

/***
 * @brief colonne de la case qui contient l'abscisse x (la forêt fait le tour : modulo C)
 * @param f : la forêt
 * @param x : position, éventuellement négative ou au moins égale à C
 * @return la colonne, entre 0 et C - 1
 */
int columnOf(t_foret *f, float x);

/***
 * @brief rangée de la case qui contient l'altitude y (au moins HMAX : dernière rangée)
 * @param f : la forêt
 * @param y : altitude
 * @return la rangée, entre 0 et HMAX - 1
 */
int rowOf(t_foret *f, float y);

/* ---------------------------------------------------------------- à compléter : vos prototypes, à partir d'ici */

/***
 * @brief crée une forêt et alloue son tableau d'arbres ainsi que ses grilles d'occupation et de lumière
 * @param K : nombre d'arbres
 * @param E : écartement entre deux arbres
 * @param HMAX : nombre de rangées des grilles
 * @param A : part de lumière absorbée par chaque extrémité
 * @param P_max : nombre max de rameaux par arbre avant troncature
 * @return la forêt initialisée
 */
t_foret createForest(int K, int E, int HMAX, double A, int P_max);

/***
 * @brief libère tous les arbres et les grilles allouées pour la forêt
 * @param f : la forêt à libérer
 */
void freeForest(t_foret *f);

/***
 * @brief plante les K arbres de la forêt et met leurs pieds dans la grille d'occupation
 * @param f : la forêt
 * @param seed : graine aléatoire de la forêt
 * @param identique : 1 si tous les pieds sont à 1, 0 si tirés entre 0.5 et 1.5
 */
void plantForest(t_foret *f, int seed, int identique);

/***
 * @brief incrémente le compteur de la grille d'occupation pour la case du rameau r
 * @param f : la forêt
 * @param r : rameau à ajouter
 */
void addBranchToGrid(t_foret *f, t_rameau *r);

/***
 * @brief ajoute récursivement tous les rameaux d'un arbre dans la grille d'occupation
 * @param f : la forêt
 * @param r : racine du sous-arbre
 */
void addTreeToGrid(t_foret *f, t_rameau *r);

/***
 * @brief calcule la grille de lumière colonne par colonne, du haut vers le bas
 * @param f : la forêt
 */
void computeLight(t_foret *f);

/***
 * @brief renvoie la lumière reçue dans la case du rameau r
 * @param f : la forêt
 * @param r : le rameau
 * @return la lumière entre 0 et 1
 */
double getLight(t_foret *f, t_rameau *r);

/***
 * @brief simule la pousse de la forêt pendant nbSaisons saisons
 * @param f : la forêt
 * @param nbSaisons : nombre de saisons à simuler
 */
void simulateForest(t_foret *f, int nbSaisons);

#endif //FORET_FORET_H
