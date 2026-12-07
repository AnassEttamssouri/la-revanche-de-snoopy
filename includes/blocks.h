#ifndef BLOCKS_H
#define BLOCKS_H

#include "types.h"

/**
 * @brief Indique si la case arrete un deplacement (mur, bloc, bord du plateau).
 *        Bloquants : cassable (1), fleche (2), invincible (4), poussable (6),
 *        bloc 5 tant qu'il est visible (blinkVisible == 1), et tout ce qui est
 *        hors du plateau. Les pieges (3) et oiseaux (9) NE sont PAS bloquants :
 *        c'est le module player qui gere la mort / la capture.
 * @param[in] state Etat de partie.
 * @param[in] row   Ligne de la case.
 * @param[in] col   Colonne de la case.
 * @return 1 si la case est bloquante, 0 sinon.
 */
int blocks_is_blocking(const GameState *state, int row, int col);

/**
 * @brief Casse le bloc cassable (1) situe en (row, col) : il devient vide et
 *        ne libere aucun objet. Un bloc invincible ne se casse jamais.
 * @param[in,out] state Etat de partie.
 * @param[in]     row   Ligne du bloc vise (case devant Snoopy).
 * @param[in]     col   Colonne du bloc vise.
 * @return 1 si un bloc a ete casse, 0 sinon.
 */
int blocks_break(GameState *state, int row, int col);

/**
 * @brief Pousse le bloc situe en (row, col) dans la direction (dRow, dCol).
 *        - bloc 6 (une fois) : avance d'UNE case si elle est vide et dans le plateau,
 *          puis est verrouille (pushedLocked = 1) : il ne bougera plus ;
 *        - bloc 2 (fleche) : glisse jusqu'au premier obstacle (case non vide) ou
 *          au bord ; s'il est deja colle, il ne bouge pas ;
 *        - tout autre bloc : ne bouge pas.
 * @param[in,out] state Etat de partie.
 * @param[in]     row   Ligne du bloc pousse.
 * @param[in]     col   Colonne du bloc pousse.
 * @param[in]     dRow  Direction verticale de la poussee (-1, 0, +1).
 * @param[in]     dCol  Direction horizontale de la poussee (-1, 0, +1).
 * @return 1 si le bloc a bouge, 0 sinon (Snoopy reste alors sur place).
 */
int blocks_push(GameState *state, int row, int col, int dRow, int dCol);

#endif /* BLOCKS_H */
