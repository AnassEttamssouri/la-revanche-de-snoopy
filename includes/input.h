#ifndef INPUT_H
#define INPUT_H

#include "config.h"

/**
 * @brief Lit une touche du clavier de maniere non bloquante (sans Entree).
 * @return Code touche interne (KEY_UP, KEY_DOWN, KEY_LEFT, KEY_RIGHT,
 *         KEY_BREAK, KEY_PAUSE, KEY_SAVE, KEY_QUIT) ou KEY_NONE si aucune touche.
 */
int input_read_key(void);

/**
 * @brief Lit une chaine de caracteres saisie au clavier (ex: mot de passe, fichier, pseudo).
 * @param[out] buffer     Tampon recevant la chaine lue (toujours termine par '\0').
 * @param[in]  bufferSize Taille maximale du tampon (incluant '\0').
 * @return 1 si une chaine non vide a ete lue, 0 sinon.
 */
int input_read_line(char *buffer, int bufferSize);

/**
 * @brief Attend qu'une touche quelconque soit pressee (utile sur les ecrans de pause/regles).
 */
void input_wait_key(void);

#endif /* INPUT_H */
