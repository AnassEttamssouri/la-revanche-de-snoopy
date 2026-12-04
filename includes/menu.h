#ifndef MENU_H
#define MENU_H

#include "types.h"

/**
 * @brief Affiche le menu principal et retourne le choix valide de l'utilisateur (1..6).
 * @return Numero de l'option selectionnee entre 1 et 6.
 */
int menu_display_main(void);

/**
 * @brief Affiche l'ecran des regles du jeu, des touches et de la legende des blocs.
 */
void menu_show_rules(void);

/**
 * @brief Demande un mot de passe au joueur pour lancer directement un niveau.
 * @return Numero de niveau (1 .. MAX_LEVELS) si le mot de passe est valide, -1 sinon.
 */
int menu_prompt_password(void);

/**
 * @brief Demande le nom du fichier de sauvegarde et tente de charger la partie.
 * @param state [OUT] Etat du jeu charge en cas de succes.
 * @return 1 si la partie a ete chargee avec succes, 0 sinon.
 */
int menu_prompt_load_game(GameState *state);

/**
 * @brief Affiche le tableau des meilleurs scores enregistres.
 */
void menu_show_scores(void);

#endif /* MENU_H */
