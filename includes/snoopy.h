#ifndef SNOOPY_H
#define SNOOPY_H

#include "types.h"

/**
 * @brief Deplace Snoopy dans une direction si possible, gere les oiseaux et blocs poussables.
 * @param[in,out] state     Etat courant de la partie.
 * @param[in]     direction Direction souhaitee (DIR_UP, DIR_DOWN, DIR_LEFT, DIR_RIGHT).
 * @return 1 si Snoopy s'est effectivement deplace, 0 sinon.
 */
int snoopy_move(GameState *state, Direction direction);

/**
 * @brief Tente de casser le bloc cassable (TILE_BREAKABLE) situe devant Snoopy.
 * @param[in,out] state Etat courant de la partie.
 * @return 1 si un bloc a ete casse, 0 sinon.
 */
int snoopy_break_block(GameState *state);

/**
 * @brief Verifie si la position de Snoopy coincide avec une balle active.
 * @param[in] state Etat courant de la partie.
 * @return 1 si collision avec une balle, 0 sinon.
 */
int snoopy_check_ball_collision(const GameState *state);

#endif /* SNOOPY_H */
