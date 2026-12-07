#include "blocks_timed.h"
#include <stddef.h>

int blocks_timed_update(GameState *state, GameClock *clock, long nowMs) {
    if (state == NULL || clock == NULL) {
        return 0;
    }
    if (nowMs - clock->lastBlinkMs < BLINK_INTERVAL_MS) {
        return 0;
    }

    /* Les blocs sont caches et vont reapparaitre : on attend si Snoopy est dessus
       (on ne touche pas a l'horloge, donc on retente au tour suivant). */
    if (!state->blinkVisible &&
        state->grid[state->snoopy.row][state->snoopy.col] == TILE_BLINK) {
        return 0;
    }

    state->blinkVisible = !state->blinkVisible;
    clock->lastBlinkMs = nowMs;
    return 1;
}
