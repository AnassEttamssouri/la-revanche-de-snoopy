#define _POSIX_C_SOURCE 200809L

#include <stddef.h>
#include "timer.h"

#ifdef _WIN32
#include <windows.h>
#else
#include <time.h>
#endif

long timer_now_ms(void) {
    static long long origin = -1;   /* origine = 1er appel : evite le depassement de long */
    long long now;

#ifdef _WIN32
    now = (long long)GetTickCount64();
#else
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    now = (long long)ts.tv_sec * 1000LL + ts.tv_nsec / 1000000LL;
#endif

    if (origin < 0) {
        origin = now;
    }
    return (long)(now - origin);
}

void timer_clock_reset(GameClock *clock, long nowMs) {
    if (clock == NULL) {
        return;
    }
    clock->lastSecondMs = nowMs;
    clock->lastBallMs = nowMs;
    clock->lastBlinkMs = nowMs;
}

int timer_tick(GameState *state, GameClock *clock, long nowMs) {
    if (state == NULL || clock == NULL) {
        return 0;
    }

    /* Une seconde (ou plus) s'est ecoulee : on decompte autant de secondes entieres */
    while (nowMs - clock->lastSecondMs >= 1000 && state->timeRemaining > 0) {
        state->timeRemaining--;
        clock->lastSecondMs += 1000;
    }
    if (state->timeRemaining <= 0) {
        state->timeRemaining = 0;
        return 1;
    }
    return 0;
}
