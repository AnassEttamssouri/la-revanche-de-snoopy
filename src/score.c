#include "score.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STORED_SCORES 256

static void sanitize_name(const char *src, char *dst, size_t dstSize) {
    size_t i = 0;

    if (dst == NULL || dstSize == 0) {
        return;
    }

    if (src == NULL || src[0] == '\0') {
        snprintf(dst, dstSize, "Joueur");
        return;
    }

    while (src[i] != '\0' && i + 1 < dstSize) {
        char ch = src[i];
        if (ch == '\n' || ch == '\r' || ch == ';') {
            ch = '_';
        }
        dst[i] = ch;
        i++;
    }
    dst[i] = '\0';

    if (dst[0] == '\0') {
        snprintf(dst, dstSize, "Joueur");
    }
}

static int compare_scores_desc(const void *a, const void *b) {
    const ScoreEntry *sa = (const ScoreEntry *)a;
    const ScoreEntry *sb = (const ScoreEntry *)b;

    if (sb->score != sa->score) {
        return (sb->score > sa->score) ? 1 : -1;
    }
    if (sb->levelReached != sa->levelReached) {
        return (sb->levelReached > sa->levelReached) ? 1 : -1;
    }
    return strcmp(sa->playerName, sb->playerName);
}

int score_compute_level(int timeRemaining) {
    if (timeRemaining <= 0) {
        return 0;
    }
    return timeRemaining * 100;
}

int score_add_level(GameState *state, int timeRemaining) {
    int gained;

    if (state == NULL) {
        return 0;
    }

    gained = score_compute_level(timeRemaining);
    state->score += gained;
    return gained;
}

int score_save(const char *playerName, int score, int levelReached) {
    FILE *file;
    char cleanName[MAX_NAME_LEN];

    if (score < 0) {
        score = 0;
    }

    sanitize_name(playerName, cleanName, sizeof(cleanName));

    file = fopen(SCORES_FILE, "a");
    if (file == NULL) {
        return 0;
    }

    fprintf(file, "%s;%d;%d\n", cleanName, score, levelReached);
    fclose(file);
    return 1;
}

void score_display_top(void) {
    FILE *file;
    ScoreEntry entries[MAX_STORED_SCORES];
    int count = 0;
    char line[256];

    printf("\n=== MEILLEURS SCORES ===\n");

    file = fopen(SCORES_FILE, "r");
    if (file == NULL) {
        printf("Aucun score enregistre pour le moment.\n\n");
        return;
    }

    while (count < MAX_STORED_SCORES && fgets(line, sizeof(line), file) != NULL) {
        char nameBuf[MAX_NAME_LEN];
        int sc = 0;
        int lvl = 0;
        char *sep1 = strchr(line, ';');

        if (sep1 == NULL) {
            continue;
        }
        *sep1 = '\0';

        if (sscanf(sep1 + 1, "%d;%d", &sc, &lvl) == 2) {
            sanitize_name(line, nameBuf, sizeof(nameBuf));
            snprintf(entries[count].playerName, sizeof(entries[count].playerName), "%s", nameBuf);
            entries[count].score = sc;
            entries[count].levelReached = lvl;
            count++;
        }
    }

    fclose(file);

    if (count == 0) {
        printf("Aucun score enregistre pour le moment.\n\n");
        return;
    }

    qsort(entries, (size_t)count, sizeof(ScoreEntry), compare_scores_desc);

    {
        int limit = (count < MAX_SCORES_DISPLAY) ? count : MAX_SCORES_DISPLAY;
        int i;
        printf("%-4s %-20s %-10s %-8s\n", "Rang", "Joueur", "Score", "Niveau");
        printf("------------------------------------------------\n");
        for (i = 0; i < limit; i++) {
            printf("%-4d %-20s %-10d %-8d\n",
                   i + 1,
                   entries[i].playerName,
                   entries[i].score,
                   entries[i].levelReached);
        }
    }
    printf("\n");
}
