#ifndef SCORE_H
#define SCORE_H

#include "types.h"

/**
 * @brief Calcule le score obtenu pour un niveau termine.
 * @param[in] timeRemaining Temps restant en secondes (>= 0).
 * @return Score du niveau (timeRemaining * 100, ou 0 si negatif).
 */
int score_compute_level(int timeRemaining);

/**
 * @brief Ajoute le score d'un niveau au score cumule de la partie.
 * @param[in,out] state         Etat de la partie mis a jour.
 * @param[in]     timeRemaining Temps restant en secondes.
 * @return Score du niveau ajoute.
 */
int score_add_level(GameState *state, int timeRemaining);

/**
 * @brief Enregistre un score dans le fichier de classement (SCORES_FILE).
 * @param[in] playerName   Pseudo ou nom du joueur.
 * @param[in] score        Score total obtenu.
 * @param[in] levelReached Niveau atteint (1 .. MAX_LEVELS).
 * @return 1 en cas de succes, 0 en cas d'erreur.
 */
int score_save(const char *playerName, int score, int levelReached);

/**
 * @brief Affiche le classement des meilleurs scores (top MAX_SCORES_DISPLAY).
 */
void score_display_top(void);

#endif /* SCORE_H */
