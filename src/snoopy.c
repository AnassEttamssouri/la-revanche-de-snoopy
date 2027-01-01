#include "snoopy.h"
#include <stddef.h>

static void direction_to_delta(Direction dir, int *dRow, int *dCol) {
    *dRow = 0;
    *dCol = 0;

    switch (dir) {
        case DIR_UP:    *dRow = -1; break;
        case DIR_DOWN:  *dRow = 1;  break;
        case DIR_LEFT:  *dCol = -1; break;
        case DIR_RIGHT: *dCol = 1;  break;
        default: break;
    }
}

static int is_inside_grid(int row, int col) {
    return (row >= 0 && row < NB_ROWS && col >= 0 && col < NB_COLS);
}

int snoopy_move(GameState *state, Direction direction) {
    int dRow = 0;
    int dCol = 0;
    int newRow, newCol;
    int targetTile;

    if (state == NULL) {
        return 0;
    }

    direction_to_delta(direction, &dRow, &dCol);
    if (dRow == 0 && dCol == 0) {
        return 0;
    }

    /* Oriente toujours Snoopy vers la direction demandee */
    state->snoopy.facing = direction;

    newRow = state->snoopy.row + dRow;
    newCol = state->snoopy.col + dCol;

    if (!is_inside_grid(newRow, newCol)) {
        return 0;
    }

    targetTile = state->grid[newRow][newCol];

    if (targetTile == TILE_EMPTY) {
        state->snoopy.row = newRow;
        state->snoopy.col = newCol;
        return 1;
    }

    if (targetTile == TILE_BIRD) {
        state->grid[newRow][newCol] = TILE_EMPTY;
        if (state->birdsRemaining > 0) {
            state->birdsRemaining--;
        }
        state->snoopy.row = newRow;
        state->snoopy.col = newCol;
        return 1;
    }

    if (targetTile == TILE_PUSH_ONCE && !state->pushedLocked[newRow][newCol]) {
        int pushRow = newRow + dRow;
        int pushCol = newCol + dCol;

        if (is_inside_grid(pushRow, pushCol) && state->grid[pushRow][pushCol] == TILE_EMPTY) {
            state->grid[pushRow][pushCol] = TILE_PUSH_ONCE;
            state->pushedLocked[pushRow][pushCol] = 1;

            state->grid[newRow][newCol] = TILE_EMPTY;
            state->pushedLocked[newRow][newCol] = 0;

            state->snoopy.row = newRow;
            state->snoopy.col = newCol;
            return 1;
        }
    }

    return 0;
}

int snoopy_break_block(GameState *state) {
    int dRow = 0;
    int dCol = 0;
    int targetRow, targetCol;

    if (state == NULL) {
        return 0;
    }

    direction_to_delta(state->snoopy.facing, &dRow, &dCol);
    targetRow = state->snoopy.row + dRow;
    targetCol = state->snoopy.col + dCol;

    if (!is_inside_grid(targetRow, targetCol)) {
        return 0;
    }

    if (state->grid[targetRow][targetCol] == TILE_BREAKABLE) {
        state->grid[targetRow][targetCol] = TILE_EMPTY;
        return 1;
    }

    return 0;
}

int snoopy_check_ball_collision(const GameState *state) {
    int i;

    if (state == NULL) {
        return 0;
    }

    for (i = 0; i < state->ballCount && i < MAX_BALLS; i++) {
        if (state->balls[i].active &&
            state->balls[i].row == state->snoopy.row &&
            state->balls[i].col == state->snoopy.col) {
            return 1;
        }
    }

    return 0;
}
