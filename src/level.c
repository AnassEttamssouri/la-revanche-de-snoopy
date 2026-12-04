#include "level.h"
#include <stdio.h>
#include <string.h>

int level_build_path(int levelNumber, char *buffer, int bufferSize) {
    int written;

    if (buffer == NULL || bufferSize <= 0 || levelNumber <= 0) {
        return 0;
    }

    written = snprintf(buffer, (size_t)bufferSize, "%s/level%d.txt", LEVELS_DIR, levelNumber);
    if (written < 0 || written >= bufferSize) {
        return 0;
    }

    return 1;
}

int level_load(GameState *state, int levelNumber) {
    char path[MAX_FILENAME_LEN];
    FILE *file;
    int tempGrid[NB_ROWS][NB_COLS];
    int r, c;
    int birdCount = 0;
    int ballCount = 0;
    int snoopyFound = 0;
    int snoopyRow = 0;
    int snoopyCol = 0;

    if (state == NULL || levelNumber < 1 || levelNumber > MAX_LEVELS) {
        return 0;
    }

    if (!level_build_path(levelNumber, path, sizeof(path))) {
        return 0;
    }

    file = fopen(path, "r");
    if (file == NULL) {
        return 0;
    }

    for (r = 0; r < NB_ROWS; r++) {
        for (c = 0; c < NB_COLS; c++) {
            int val = 0;
            if (fscanf(file, "%d", &val) != 1 || val < TILE_EMPTY || val > TILE_BIRD) {
                fclose(file);
                return 0;
            }
            tempGrid[r][c] = val;
        }
    }

    fclose(file);

    /* Reinitialisation des etats propres au niveau (lives et score preserves) */
    memset(state->pushedLocked, 0, sizeof(state->pushedLocked));
    memset(state->balls, 0, sizeof(state->balls));

    for (r = 0; r < NB_ROWS; r++) {
        for (c = 0; c < NB_COLS; c++) {
            int cell = tempGrid[r][c];

            if (cell == TILE_SNOOPY) {
                snoopyRow = r;
                snoopyCol = c;
                snoopyFound = 1;
                state->grid[r][c] = TILE_EMPTY;
            } else if (cell == TILE_BALL) {
                if (ballCount < MAX_BALLS) {
                    state->balls[ballCount].row = r;
                    state->balls[ballCount].col = c;
                    state->balls[ballCount].dRow = 1;
                    state->balls[ballCount].dCol = 1;
                    state->balls[ballCount].active = 1;
                    ballCount++;
                }
                state->grid[r][c] = TILE_EMPTY;
            } else if (cell == TILE_BIRD) {
                birdCount++;
                state->grid[r][c] = TILE_BIRD;
            } else {
                state->grid[r][c] = cell;
            }
        }
    }

    if (!snoopyFound) {
        return 0;
    }

    state->currentLevel = levelNumber;
    state->timeRemaining = LEVEL_TIME_SEC;
    state->birdsRemaining = birdCount;
    state->blinkVisible = 1;
    state->ballCount = ballCount;
    state->snoopy.row = snoopyRow;
    state->snoopy.col = snoopyCol;
    state->snoopy.facing = DIR_RIGHT;
    state->paused = 0;
    state->running = 1;

    return 1;
}

int level_is_completed(const GameState *state) {
    if (state == NULL) {
        return 0;
    }
    return (state->birdsRemaining <= 0) ? 1 : 0;
}
