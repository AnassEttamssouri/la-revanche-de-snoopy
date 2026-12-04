#ifndef PASSWORD_H
#define PASSWORD_H

#include "config.h"

/**
 * @brief Recupere le mot de passe associe a un niveau donne.
 * @param[in] levelNumber Numero du niveau (1 .. MAX_LEVELS).
 * @return Pointeur vers la chaine du mot de passe, ou NULL si invalide.
 */
const char *password_get_for_level(int levelNumber);

/**
 * @brief Recherche le numero de niveau correspondant a un mot de passe.
 * @param[in] password Mot de passe saisi par l'utilisateur.
 * @return Numero du niveau (1 .. MAX_LEVELS) si trouve, 0 sinon.
 */
int password_find_level(const char *password);

#endif /* PASSWORD_H */
