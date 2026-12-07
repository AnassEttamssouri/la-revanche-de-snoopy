#include "ball.h"
#include <stddef.h>

void ball_step(Ball *ball) {
    if (ball == NULL) {
        return;
    }
    /* Rebond : on inverse la direction avant de sortir du plateau */
    if (ball->row + ball->dRow < 0 || ball->row + ball->dRow >= NB_ROWS) {
        ball->dRow = -ball->dRow;
    }
    if (ball->col + ball->dCol < 0 || ball->col + ball->dCol >= NB_COLS) {
        ball->dCol = -ball->dCol;
    }
    ball->row += ball->dRow;
    ball->col += ball->dCol;
}

int ball_update(GameState *state, GameClock *clock, long nowMs) {
    int i;

    if (state == NULL || clock == NULL) {
        return 0;
    }
    if (nowMs - clock->lastBallMs < BALL_TICK_MS) {
        return 0;
    }

    for (i = 0; i < state->ballCount; i++) {
        if (state->balls[i].active) {
            ball_step(&state->balls[i]);
        }
    }

    clock->lastBallMs += BALL_TICK_MS;
    if (nowMs - clock->lastBallMs >= BALL_TICK_MS) {
        clock->lastBallMs = nowMs;   /* trop de retard : on resynchronise */
    }
    return 1;
}

int ball_hits_snoopy(const GameState *state) {
    int i;

    if (state == NULL) {
        return 0;
    }
    for (i = 0; i < state->ballCount; i++) {
        if (state->balls[i].active &&
            state->balls[i].row == state->snoopy.row &&
            state->balls[i].col == state->snoopy.col) {
            return 1;
        }
    }
    return 0;
}
