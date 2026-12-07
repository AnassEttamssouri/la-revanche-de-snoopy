#ifndef BLOCKS_TIMED_H
#define BLOCKS_TIMED_H

#include "types.h"
#include "timer.h"

/**
 * @brief Fait apparaitre / disparaitre les blocs 5 (TILE_BLINK) toutes les
 *        BLINK_INTERVAL_MS en basculant state->blinkVisible. Un bloc ne
 *        reapparait jamais sur Snoopy : la reapparition est repoussee tant
 *        que Snoopy est sur un bloc 5. Ne pas appeler pendant la pause.
 * @param[in,out] state Etat de partie (blinkVisible).
 * @param[in,out] clock Horloges (lastBlinkMs).
 * @param[in]     nowMs Instant courant.
 * @return 1 si l'etat a change (la grille doit etre redessinee), sinon 0.
 */
int blocks_timed_update(GameState *state, GameClock *clock, long nowMs);

#endif /* BLOCKS_TIMED_H */
