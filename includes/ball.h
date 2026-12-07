#ifndef BALL_H
#define BALL_H

#include "types.h"
#include "timer.h"

/**
 * @brief Avance une balle d'un pas en diagonale. Si le pas sortirait du plateau,
 *        la direction concernee est inversee (les deux dans un coin) AVANT d'avancer :
 *        la balle reste toujours dans la matrice. Le decor est ignore.
 * @param[in,out] ball Balle a deplacer.
 */
void ball_step(Ball *ball);

/**
 * @brief Fait avancer toutes les balles actives d'un pas si BALL_TICK_MS s'est ecoule
 *        (vitesse fixe). Un seul pas par appel : la collision doit etre testee
 *        apres chaque pas avec ball_hits_snoopy.
 *        Ne pas appeler pendant la pause.
 * @param[in,out] state Etat de partie (balles mises a jour).
 * @param[in,out] clock Horloges (lastBallMs mis a jour).
 * @param[in]     nowMs Instant courant.
 * @return 1 si les balles ont avance, 0 sinon.
 */
int ball_update(GameState *state, GameClock *clock, long nowMs);

/**
 * @brief Indique si une balle active est sur la case de Snoopy.
 *        A appeler apres CHAQUE deplacement (de Snoopy ET des balles) : cela
 *        couvre aussi le cas ou Snoopy et la balle se croisent.
 * @param[in] state Etat de partie.
 * @return 1 si Snoopy est touche (=> perte d'une vie), sinon 0.
 */
int ball_hits_snoopy(const GameState *state);

#endif /* BALL_H */
