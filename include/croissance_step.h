#ifndef FICHIERS_FOURNIS_CROISSANCE_STEP_H
#define FICHIERS_FOURNIS_CROISSANCE_STEP_H

#include "arbre.h"
#include "queue.h"

typedef struct s_arbre_step
{
    t_arbre arbre;
    t_queue queue;
} t_arbre_step;

/***
 * @brief crée un arbre pour la pousse saison par saison (avec la file de bourgeons initialisée au pied)
 * @param x : position x du pied
 * @param y : hauteur du pied
 * @param seed : graine aléatoire
 * @return la structure t_arbre_step créée
 */
t_arbre_step createTreeStep(float x, float y, int seed);

/***
 * @brief fait pousser l'arbre d'une saison en pleine lumière
 * @param p_arbre_step : adresse de l'arbre et de sa file de bourgeons
 * @param saison : numéro de la saison
 */
void growTreeStep(t_arbre_step *p_arbre_step, int saison);

#endif //FICHIERS_FOURNIS_CROISSANCE_STEP_H