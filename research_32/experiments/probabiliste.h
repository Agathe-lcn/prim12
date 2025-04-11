/**
 * \file probabiliste.h
 * 
 * Ce fichier contient les signatures des fonctions implémentant les stratégies :
 * - La stratégie probabiliste, qui calcule une moyenne des cartes jouées pour décider du pari.
 * - La stratégie agressive, qui utilise les cartes extrêmes pour parier et jouer.
 */

#ifndef PROBABILISTE_H
#define PROBABILISTE_H

#include "../../include/player.h"
#include "../../include/board.h"
#include "../../include/card.h"
#include "../../include/interface.h"

/**
 * \brief Implémente une stratégie probabiliste pour parier et jouer des cartes.
 * \param p La joueuse qui effectue le pari et joue les cartes.
 * \param b Le plateau de jeu contenant les informations sur les équipes et les cartes mises de côté.
 * \return Un entier représentant le pari de la joueuse (0 pour Défaite, 1 pour Victoire).
 */
int probabiliste(player p, board b);

/**
 * \brief Implémente une stratégie agressive pour parier et jouer des cartes.
 * \param p La joueuse qui effectue le pari et joue les cartes.
 * \param b Le plateau de jeu contenant les informations sur les équipes et les cartes mises de côté.
 * \return Un entier représentant le pari de la joueuse (0 pour Défaite, 1 pour Victoire).
 */
int agressive(player p, board b);

#endif // PROBABILISTE_H