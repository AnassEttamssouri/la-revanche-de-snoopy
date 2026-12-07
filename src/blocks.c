#include "blocks.h"
#include <stddef.h>

/* La case (row, col) est-elle dans le plateau ? */
static int in_board(int row, int col) {
    return row >= 0 && row < NB_ROWS && col >= 0 && col < NB_COLS;
}

int blocks_is_blocking(const GameState *state, int row, int col) {
    if (state == NULL || !in_board(row, col)) {
        return 1;
    }
    switch (state->grid[row][col]) {
    case TILE_BREAKABLE:
    case TILE_PUSH_AUTO:
    case TILE_INVINCIBLE:
    case TILE_PUSH_ONCE:
        return 1;
    case TILE_BLINK:
        return state->blinkVisible ? 1 : 0;   /* cache = traversable */
    default:
        return 0;
    }
}

int blocks_break(GameState *state, int row, int col) {
    if (state == NULL || !in_board(row, col)) {
        return 0;
    }
    if (state->grid[row][col] != TILE_BREAKABLE) {   /* invincible : jamais casse */
        return 0;
    }
    state->grid[row][col] = TILE_EMPTY;              /* aucun objet libere */
    return 1;
}

int blocks_push(GameState *state, int row, int col, int dRow, int dCol) {
    int tile, nRow, nCol;

    if (state == NULL || !in_board(row, col) || (dRow == 0 && dCol == 0)) {
        return 0;
    }
    tile = state->grid[row][col];
    nRow = row + dRow;
    nCol = col + dCol;

    if (tile == TILE_PUSH_ONCE) {
        /* une seule poussee dans la vie du bloc, d'une case, vers une case vide */
        if (state->pushedLocked[row][col] ||
            !in_board(nRow, nCol) || state->grid[nRow][nCol] != TILE_EMPTY) {
            return 0;
        }
        state->grid[nRow][nCol] = TILE_PUSH_ONCE;
        state->grid[row][col] = TILE_EMPTY;
        state->pushedLocked[row][col] = 0;
        state->pushedLocked[nRow][nCol] = 1;
        return 1;
    }

    if (tile == TILE_PUSH_AUTO) {
        /* glisse tant que la case suivante est dans le plateau et vide */
        int cRow = row, cCol = col;
        while (in_board(cRow + dRow, cCol + dCol) &&
               state->grid[cRow + dRow][cCol + dCol] == TILE_EMPTY) {
            cRow += dRow;
            cCol += dCol;
        }
        if (cRow == row && cCol == col) {
            return 0;   /* deja colle a un obstacle */
        }
        state->grid[cRow][cCol] = TILE_PUSH_AUTO;
        state->grid[row][col] = TILE_EMPTY;
        return 1;
    }

    return 0;   /* les autres blocs ne bougent pas */
}
