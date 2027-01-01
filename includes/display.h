#ifndef DISPLAY_H
#define DISPLAY_H

#include "types.h"

/**
 * @brief Initialise l'affichage console (curseur, encodage/couleurs).
 */
void display_init(void);

/**
 * @brief Efface completement l'ecran console.
 */
void display_clear(void);

/**
 * @brief Affiche la barre d'informations, la grille de jeu et la legende.
 * @param[in] state Etat courant de la partie.
 */
void display_render(const GameState *state);

/**
 * @brief Affiche un message centre ou un bandeau d'information (pause, sauvegarde, fin).
 * @param[in] title   Titre principal.
 * @param[in] message Message detaille.
 */
void display_message(const char *title, const char *message);

#endif /* DISPLAY_H */
