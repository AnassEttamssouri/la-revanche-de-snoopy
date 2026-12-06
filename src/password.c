#include "password.h"
#include <stddef.h>
#include <string.h>

static const char *const LEVEL_PASSWORDS[MAX_LEVELS] = {
    "SNOOPY1",
    "WOODSTOCK",
    "SNOOPY3"
};

const char *password_get_for_level(int levelNumber) {
    if (levelNumber < 1 || levelNumber > MAX_LEVELS) {
        return NULL;
    }
    return LEVEL_PASSWORDS[levelNumber - 1];
}

int password_find_level(const char *password) {
    int i;

    if (password == NULL || password[0] == '\0') {
        return 0;
    }

    for (i = 0; i < MAX_LEVELS; i++) {
        if (strcmp(password, LEVEL_PASSWORDS[i]) == 0) {
            return i + 1;
        }
    }

    return 0;
}
