#ifndef LEVEL_H
#define LEVEL_H

#include "types.h"

/**
 * @brief Construit le chemin complet d'un fichier de niveau selon son numero.
 * @param[in]  levelNumber Numero du niveau (1 .. MAX_LEVELS).
 * @param[out] buffer      Tampon recevant le chemin du fichier.
 * @param[in]  bufferSize  Taille maximale du tampon.
 * @return 1 en cas de succes, 0 sinon.
 */
int level_build_path(int levelNumber, char *buffer, int bufferSize);

/**
 * @brief Charge un niveau depuis un fichier texte et initialise l'etat du niveau.
 * @param[in,out] state       Etat de partie a mettre a jour (lives et score preserves).
 * @param[in]     levelNumber Numero du niveau a charger (1 .. MAX_LEVELS).
 * @return 1 en cas de succes, 0 en cas d'erreur (fichier absent ou invalide).
 */
int level_load(GameState *state, int levelNumber);

/**
 * @brief Indique si le niveau courant est resolu (tous les oiseaux recuperes).
 * @param[in] state Etat courant de la partie.
 * @return 1 si birdsRemaining <= 0, 0 sinon.
 */
int level_is_completed(const GameState *state);

#endif
