/* Tests de la partie C : timer, ball, blocks, blocks_timed + chargement de level3 */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "level.h"
#include "timer.h"
#include "ball.h"
#include "blocks.h"
#include "blocks_timed.h"

int main(void) {
    GameState s; GameClock c; int i, k;

    /* niveau 3 : charge, 4 oiseaux, au moins une balle, Snoopy trouve */
    memset(&s, 0, sizeof s);
    assert(level_load(&s, 3));
    assert(s.birdsRemaining == BIRDS_PER_LEVEL && s.ballCount == 1);
    assert(s.snoopy.row == 5 && s.snoopy.col == 10);

    /* timer : decompte, pause (pas d'appel + reset), fin */
    memset(&c, 0, sizeof c); s.timeRemaining = 120;
    timer_clock_reset(&c, 1000);
    assert(!timer_tick(&s, &c, 1999) && s.timeRemaining == 120);
    assert(!timer_tick(&s, &c, 2000) && s.timeRemaining == 119);
    assert(!timer_tick(&s, &c, 5000) && s.timeRemaining == 116);
    timer_clock_reset(&c, 900000);                     /* fin de pause */
    assert(!timer_tick(&s, &c, 900500) && s.timeRemaining == 116);
    s.timeRemaining = 1;
    assert(timer_tick(&s, &c, 901500) && s.timeRemaining == 0);
    assert(timer_tick(&s, &c, 999999) && s.timeRemaining == 0);

    /* balle : rebond coins, reste dans le plateau, vitesse fixe, ignore le decor */
    memset(&s, 0, sizeof s);
    s.ballCount = 1; s.balls[0].active = 1;
    s.balls[0].row = 0; s.balls[0].col = 0; s.balls[0].dRow = -1; s.balls[0].dCol = -1;
    ball_step(&s.balls[0]);
    assert(s.balls[0].row == 1 && s.balls[0].col == 1 && s.balls[0].dRow == 1 && s.balls[0].dCol == 1);
    s.balls[0].row = NB_ROWS - 1; s.balls[0].col = NB_COLS - 1;
    ball_step(&s.balls[0]);
    assert(s.balls[0].row == NB_ROWS - 2 && s.balls[0].col == NB_COLS - 2);
    for (i = 0; i < 10000; i++) {
        ball_step(&s.balls[0]);
        assert(s.balls[0].row >= 0 && s.balls[0].row < NB_ROWS);
        assert(s.balls[0].col >= 0 && s.balls[0].col < NB_COLS);
    }
    s.balls[0].row = 5; s.balls[0].col = 5; s.balls[0].dRow = 1; s.balls[0].dCol = 1;
    s.grid[6][6] = TILE_INVINCIBLE;
    timer_clock_reset(&c, 0);
    assert(!ball_update(&s, &c, BALL_TICK_MS - 1) && s.balls[0].row == 5);
    assert(ball_update(&s, &c, BALL_TICK_MS) && s.balls[0].row == 6 && s.balls[0].col == 6);
    assert(ball_update(&s, &c, 100000) && c.lastBallMs == 100000);    /* resync */
    s.balls[0].row = 3; s.balls[0].col = 4; s.snoopy.row = 3; s.snoopy.col = 4;
    assert(ball_hits_snoopy(&s));
    s.balls[0].active = 0; assert(!ball_hits_snoopy(&s));

    /* blocs */
    memset(&s, 0, sizeof s); s.blinkVisible = 1;
    s.grid[1][1] = TILE_BREAKABLE; s.grid[1][2] = TILE_INVINCIBLE;
    assert(blocks_is_blocking(&s, 1, 1) && blocks_is_blocking(&s, 1, 2));
    assert(blocks_is_blocking(&s, -1, 0) && blocks_is_blocking(&s, 0, NB_COLS));
    assert(!blocks_is_blocking(&s, 0, 0));
    s.grid[0][0] = TILE_TRAP; s.grid[0][1] = TILE_BIRD;
    assert(!blocks_is_blocking(&s, 0, 0) && !blocks_is_blocking(&s, 0, 1));
    assert(blocks_break(&s, 1, 1) && s.grid[1][1] == TILE_EMPTY);
    assert(!blocks_break(&s, 1, 2) && s.grid[1][2] == TILE_INVINCIBLE);
    assert(!blocks_break(&s, -1, 0));
    /* poussable : une fois, une case */
    s.grid[5][5] = TILE_PUSH_ONCE;
    assert(blocks_push(&s, 5, 5, 0, 1) && s.grid[5][6] == TILE_PUSH_ONCE && s.grid[5][5] == TILE_EMPTY);
    assert(s.pushedLocked[5][6] == 1 && s.pushedLocked[5][5] == 0);
    assert(!blocks_push(&s, 5, 6, 0, 1) && s.grid[5][6] == TILE_PUSH_ONCE);   /* deja pousse */
    s.grid[7][7] = TILE_PUSH_ONCE; s.grid[7][8] = TILE_BIRD;
    assert(!blocks_push(&s, 7, 7, 0, 1));                                      /* obstacle */
    s.grid[0][5] = TILE_PUSH_ONCE;
    assert(!blocks_push(&s, 0, 5, -1, 0));                                     /* bord */
    /* fleche : glisse jusqu'au premier obstacle ou au bord */
    memset(&s, 0, sizeof s);
    s.grid[4][1] = TILE_PUSH_AUTO; s.grid[4][10] = TILE_BIRD;
    assert(blocks_push(&s, 4, 1, 0, 1) && s.grid[4][9] == TILE_PUSH_AUTO && s.grid[4][1] == TILE_EMPTY);
    assert(!blocks_push(&s, 4, 9, 0, 1));
    assert(blocks_push(&s, 4, 9, 1, 0) && s.grid[NB_ROWS - 1][9] == TILE_PUSH_AUTO);
    assert(!blocks_push(&s, NB_ROWS - 1, 9, 1, 0));
    s.grid[2][2] = TILE_INVINCIBLE; assert(!blocks_push(&s, 2, 2, 0, 1));

    /* blocs 5 : bascule, bloquant seulement si visible, jamais sur Snoopy */
    memset(&s, 0, sizeof s); s.blinkVisible = 1;
    s.grid[3][3] = TILE_BLINK;
    timer_clock_reset(&c, 0);
    assert(blocks_is_blocking(&s, 3, 3));
    assert(!blocks_timed_update(&s, &c, BLINK_INTERVAL_MS - 1));
    assert(blocks_timed_update(&s, &c, BLINK_INTERVAL_MS) && !s.blinkVisible);
    assert(!blocks_is_blocking(&s, 3, 3));
    s.snoopy.row = 3; s.snoopy.col = 3;                     /* Snoopy dans le bloc cache */
    assert(!blocks_timed_update(&s, &c, 2 * BLINK_INTERVAL_MS) && !s.blinkVisible);
    s.snoopy.col = 4;                                       /* il part */
    assert(blocks_timed_update(&s, &c, 2 * BLINK_INTERVAL_MS + 40) && s.blinkVisible);

    /* tous les niveaux existants chargent encore */
    for (k = 1; k <= MAX_LEVELS; k += 2) { memset(&s, 0, sizeof s); assert(level_load(&s, k)); } /* niveaux 1 et 3 */
    puts("TOUS LES TESTS OK");
    return 0;
}
