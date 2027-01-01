#include "input.h"
#include <conio.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

int input_read_key(void) {
    int ch;

    if (!_kbhit()) {
        return KEY_NONE;
    }

    ch = _getch();

    /* Touches etendues Windows (fleches directionnelles) */
    if (ch == 0 || ch == 224) {
        int ext = _getch();
        switch (ext) {
            case 72: return KEY_UP;
            case 80: return KEY_DOWN;
            case 75: return KEY_LEFT;
            case 77: return KEY_RIGHT;
            default: return KEY_NONE;
        }
    }

    switch (toupper((unsigned char)ch)) {
        case 'I': return KEY_UP;
        case 'K': return KEY_DOWN;
        case 'J': return KEY_LEFT;
        case 'L': return KEY_RIGHT;
        case ' ': return KEY_BREAK;
        case 'P': return KEY_PAUSE;
        case 'S': return KEY_SAVE;
        case 'Q': return KEY_QUIT;
        case 27:  return KEY_QUIT; /* Touche ESC */
        default:  return KEY_NONE;
    }
}

int input_read_line(char *buffer, int bufferSize) {
    size_t len;

    if (buffer == NULL || bufferSize <= 1) {
        return 0;
    }

    /* Vide les eventuelles touches restantes dans le tampon _kbhit */
    while (_kbhit()) {
        (void)_getch();
    }

    if (fgets(buffer, bufferSize, stdin) == NULL) {
        buffer[0] = '\0';
        return 0;
    }

    len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
        len--;
    } else {
        /* Vide le reste de la ligne stdin si la saisie depasse bufferSize */
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
        }
    }

    if (len > 0 && buffer[len - 1] == '\r') {
        buffer[len - 1] = '\0';
        len--;
    }

    return (len > 0) ? 1 : 0;
}

void input_wait_key(void) {
    int ch = _getch();
    if (ch == 0 || ch == 224) {
        (void)_getch();
    }
}
