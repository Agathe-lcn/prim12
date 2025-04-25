/**
 * \file card.h
 *
 * Ce fichier décrit un ensemble de fonctions pour manipuler des cartes de jeu. 
 * Il contient des fonctions pour créer, libérer, et obtenir des informations sur les cartes :
    * - create_card : crée une nouvelle carte initialement sans valeur et lui attribue un identifiant unique entier.
    * - free_card : libère toute la mémoire allouée à la carte donnée en entrée.
    * - get_card_id : renvoie l'identifiant unique de la carte.
    * - get_card_by_id : renvoie la carte dont l'identifiant a été donné en entrée.
    * - get_value : renvoie la valeur inscrite sur la carte.
    * - set_value : remplace la valeur inscrite sur la carte par la valeur donnée en entrée.
 */
#ifndef CARD_H
#define CARD_H

/**
 * \brief Représente une carte.
 */
typedef struct card *card;

/**
 * \brief Crée une nouvelle carte initialement sans valeur et lui attribue un identifiant unique entier. 
 *        Alloue la mémoire nécessaire pour créer une nouvelle carte.
 * \return Une nouvelle carte.
 */
card create_card();

/**
 * \brief Libère toute la mémoire allouée à la carte donnée en entrée.
 * \param c La carte à libérer.
 */
void free_card(card c);

/**
 * \brief Renvoie l'identifiant unique de la carte.
 * \param c La carte dont on veut l'identifiant.
 * \return L'identifiant de la carte.
 */
int get_card_id(card c);

/**
 * \brief Renvoie la carte dont l'identifiant a été donné en entrée.
 * \param id L'identifiant de la carte.
 * \return La carte correspondant à l'identifiant donné.
 */
card get_card_by_id(int id);

/**
 * \brief Renvoie la valeur inscrite sur la carte.
 * \param c La carte dont on veut la valeur.
 * \return La valeur inscrite sur la carte.
 */
int get_value(card c);

/**
 * \brief Remplace la valeur inscrite sur la carte par la valeur donnée en entrée.
 * \param c La carte dont on veut remplacer la valeur.
 * \param value La nouvelle valeur de la carte.
 */
void set_value(card c, int value);

 
// /!\ Nouvelles fonctions de la tâche E.2 
/**
 * \brief Renvoie la couleur de la carte.
 * \param c La carte dont on veut la couleur.
 * \return La couleur de la carte.
 */
char get_card_color(card c);

// /!\ Nouvelles fonctions de la tâche E.2 
/**
 * \brief Remplace la couleur de la carte par la couleur donnée en entrée.
 * \param c La carte dont on veut remplacer la couleur.
 * \param value La nouvelle couleur de la carte.
 */
void set_color(card c,char col);

#endif // CARD_H