#ifndef TIMER_H
#define TIMER_H

#include "types.h"

/**
 * @brief Horloges internes de la partie (en millisecondes). Une seule variable
 *        GameClock est creee par la boucle de jeu et passee aux modules
 *        timer, ball et blocks_timed.
 */
typedef struct {
    long lastSecondMs;  /* Instant de la derniere seconde decomptee    */
    long lastBallMs;    /* Instant du dernier pas des balles           */
    long lastBlinkMs;   /* Instant de la derniere bascule des blocs 5  */
} GameClock;

/**
 * @brief Donne l'heure en millisecondes (monotone, origine = 1er appel).
 * @return Instant courant en ms (a passer aux autres fonctions comme nowMs).
 */
long timer_now_ms(void);

/**
 * @brief (Re)demarre toutes les horloges a "maintenant".
 *        A appeler au lancement d'un niveau, apres un chargement de sauvegarde
 *        et a la FIN d'une pause : la pause ne consomme donc aucun temps.
 * @param[out] clock Horloges a initialiser.
 * @param[in]  nowMs Instant courant (timer_now_ms()).
 */
void timer_clock_reset(GameClock *clock, long nowMs);

/**
 * @brief Decompte le temps restant : retire 1 a state->timeRemaining par seconde
 *        ecoulee. Ne jamais l'appeler pendant la pause.
 * @param[in,out] state Etat de partie (timeRemaining mis a jour, jamais < 0).
 * @param[in,out] clock Horloges de la partie.
 * @param[in]     nowMs Instant courant.
 * @return 1 si le temps est ecoule (timeRemaining == 0 => perte d'une vie), sinon 0.
 */
int timer_tick(GameState *state, GameClock *clock, long nowMs);

#endif /* TIMER_H */
