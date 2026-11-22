//
// Created by flasque on 12/10/2026.
//

#ifndef FICHIERS_FOURNIS_CROISSANCE_H
#define FICHIERS_FOURNIS_CROISSANCE_H

#include "alea.h"
#include "arbre.h"

/***
 * @brief tire au hasard si un bourgeon pousse ou non
 * @param float : probabilité de pousse, en % (ex : 95 en pleine lumière)
 * @return 1 si le bourgeon pousse, 0 sinon
 */
int canGrow(float);

/***
 * @brief tire au hasard le nombre de nouveaux rameaux (1, 2 ou 3) selon p1 et p2
 * @param p1 : pourcentage de chance d'avoir 1 rameau
 * @param p2 : pourcentage de chance d'avoir 2 rameaux
 * @return 1, 2 ou 3
 */
int howManyBranches(float p1, float p2);

/***
 * @brief borne une direction entre -80 et 80 degrés
 * @param dir : direction en degrés
 * @return la direction bornée
 */
float clampDirection(float dir);

/***
 * @brief fait pousser n nouveaux rameaux à partir d'un bourgeon b
 * @param a : arbre à modifier
 * @param b : bourgeon qui pousse
 * @param n : nombre de fils à créer
 * @param saison : numéro de la saison
 */
void growBud(t_arbre *a, t_rameau *b, int n, int saison);

/***
 * @brief fait pousser un arbre en pleine lumière pendant nb_saisons saisons
 * @param arbre : arbre à faire pousser
 * @param nb_saisons : nombre de saisons
 */
void growTree(t_arbre *arbre, int nb_saisons);
#endif //FICHIERS_FOURNIS_CROISSANCE_H
