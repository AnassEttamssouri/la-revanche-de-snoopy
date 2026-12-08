#include "display.h"
#include <stdio.h>
#include <string.h>
#include <windows.h>

static HANDLE hConsole = NULL;
static WORD defaultAttrs = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;

static void set_color(WORD attrs) {
    if (hConsole != NULL) {
        SetConsoleTextAttribute(hConsole, attrs);
    }
}

static void reset_color(void) {
    if (hConsole != NULL) {
        SetConsoleTextAttribute(hConsole, defaultAttrs);
    }
}

static void move_cursor_top(void) {
    COORD origin = {0, 0};
    if (hConsole != NULL) {
        SetConsoleCursorPosition(hConsole, origin);
    }
}

static void hide_cursor(void) {
    CONSOLE_CURSOR_INFO cursorInfo;
    if (hConsole != NULL && GetConsoleCursorInfo(hConsole, &cursorInfo)) {
        cursorInfo.bVisible = FALSE;
        SetConsoleCursorInfo(hConsole, &cursorInfo);
    }
}

static char tile_to_char(int tile, int pushedLocked) {
    switch (tile) {
        case TILE_EMPTY:      return '.';
        case TILE_BREAKABLE:  return '#';
        case TILE_PUSH_AUTO:  return '>';
        case TILE_TRAP:       return '^';
        case TILE_INVINCIBLE: return '=';
        case TILE_BLINK:      return '~';
        case TILE_PUSH_ONCE:  return pushedLocked ? 'X' : 'B';
        case TILE_SNOOPY:     return 'S';
        case TILE_BALL:       return '*';
        case TILE_BIRD:       return 'O';
        default:              return '?';
    }
}

static WORD tile_to_color(int tile, int pushedLocked) {
    switch (tile) {
        case TILE_EMPTY:      return FOREGROUND_INTENSITY;
        case TILE_BREAKABLE:  return FOREGROUND_RED | FOREGROUND_GREEN;
        case TILE_PUSH_AUTO:  return FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
        case TILE_TRAP:       return FOREGROUND_RED | FOREGROUND_INTENSITY;
        case TILE_INVINCIBLE: return FOREGROUND_BLUE | FOREGROUND_GREEN;
        case TILE_BLINK:      return FOREGROUND_BLUE | FOREGROUND_INTENSITY;
        case TILE_PUSH_ONCE:  return pushedLocked ? FOREGROUND_RED : (FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
        case TILE_SNOOPY:     return FOREGROUND_GREEN | FOREGROUND_INTENSITY;
        case TILE_BALL:       return FOREGROUND_RED | FOREGROUND_INTENSITY;
        case TILE_BIRD:       return FOREGROUND_GREEN | FOREGROUND_INTENSITY;
        default:              return defaultAttrs;
    }
}

static int find_active_ball_at(const GameState *state, int row, int col) {
    int i;
    if (state == NULL) {
        return 0;
    }
    for (i = 0; i < state->ballCount && i < MAX_BALLS; i++) {
        if (state->balls[i].active &&
            state->balls[i].row == row &&
            state->balls[i].col == col) {
            return 1;
        }
    }
    return 0;
}

void display_init(void) {
    CONSOLE_SCREEN_BUFFER_INFO info;
    hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hConsole != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hConsole, &info)) {
        defaultAttrs = info.wAttributes;
    } else {
        hConsole = NULL;
    }
    hide_cursor();
}

void display_clear(void) {
    if (hConsole != NULL) {
        CONSOLE_SCREEN_BUFFER_INFO info;
        DWORD written = 0;
        DWORD cellCount;
        COORD home = {0, 0};

        if (GetConsoleScreenBufferInfo(hConsole, &info)) {
            cellCount = (DWORD)(info.dwSize.X * info.dwSize.Y);
            FillConsoleOutputCharacterA(hConsole, ' ', cellCount, home, &written);
            FillConsoleOutputAttribute(hConsole, defaultAttrs, cellCount, home, &written);
            SetConsoleCursorPosition(hConsole, home);
            return;
        }
    }
    system("cls");
}

void display_render(const GameState *state) {
    int r, c;

    if (state == NULL) {
        return;
    }

    if (hConsole == NULL) {
        display_init();
    }

    move_cursor_top();

    set_color(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    printf("=== LA REVANCHE DE SNOOPY ===\n");
    reset_color();

    printf("Niveau : %d/%d   Score : %-7d   Vies : %-2d   Temps : %-4ds   Oiseaux : %d\n\n",
           state->currentLevel,
           MAX_LEVELS,
           state->score,
           state->lives,
           state->timeRemaining,
           state->birdsRemaining);

    for (r = 0; r < NB_ROWS; r++) {
        for (c = 0; c < NB_COLS; c++) {
            if (state->snoopy.row == r && state->snoopy.col == c) {
                set_color(FOREGROUND_GREEN | FOREGROUND_INTENSITY);
                putchar('S');
                reset_color();
            } else if (find_active_ball_at(state, r, c)) {
                set_color(FOREGROUND_RED | FOREGROUND_INTENSITY);
                putchar('*');
                reset_color();
            } else {
                int pushedLocked = state->pushedLocked[r][c];
                int tile = state->grid[r][c];
                set_color(tile_to_color(tile, pushedLocked));
                putchar(tile_to_char(tile, pushedLocked));
                reset_color();
            }
            if (c + 1 < NB_COLS) {
                putchar(' ');
            }
        }
        putchar('\n');
    }

    printf("\nDeplacement : Fleches / IJKL | Casser : ESPACE | Pause : P | Sauvegarde : S | Quitter : Q\n");
    printf("Legende : S=Snoopy  *=Balle  O=Oiseau  #=Cassable  B=Poussable(1x)  >=Auto  ^=Piege  ~=Clignotant\n");
    fflush(stdout);
}

void display_message(const char *title, const char *message) {
    printf("\n--- %s ---\n%s\n",
           title ? title : "INFO",
           message ? message : "");
    fflush(stdout);
}
