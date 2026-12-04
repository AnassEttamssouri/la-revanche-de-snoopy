#ifndef TYPES_H
#define TYPES_H

#include "config.h"

/**
 * @brief Directions cardinales de deplacement et d'orientation de Snoopy.
 */
typedef enum {
    DIR_UP = 0,
    DIR_DOWN,
    DIR_LEFT,
    DIR_RIGHT
} Direction;

/**
 * @brief Represente le personnage Snoopy sur le plateau.
 */
typedef struct {
    int row;            /* Indice de ligne courant (0 .. NB_ROWS - 1)   */
    int col;            /* Indice de colonne courant (0 .. NB_COLS - 1) */
    Direction facing;   /* Derniere direction visee (pour casser)       */
} Snoopy;

/**
 * @brief Represente une balle rebondissant en diagonale.
 */
typedef struct {
    int row;            /* Indice de ligne courant                      */
    int col;            /* Indice de colonne courant                    */
    int dRow;           /* Vecteur vertical (-1 ou +1)                  */
    int dCol;           /* Vecteur horizontal (-1 ou +1)                */
    int active;         /* 1 si la balle est active, 0 sinon            */
} Ball;

/**
 * @brief Etat complet d'une partie en cours (utilisable pour jeu & sauvegarde).
 */
typedef struct {
    int currentLevel;                       /* Niveau courant (1 .. MAX_LEVELS) */
    int lives;                              /* Vies restantes                   */
    int score;                              /* Score cumule                     */
    int timeRemaining;                      /* Temps restant en secondes        */
    int birdsRemaining;                     /* Nombre d'oiseaux restants        */
    int grid[NB_ROWS][NB_COLS];             /* Matrice du decor (0 .. 9)        */
    int pushedLocked[NB_ROWS][NB_COLS];     /* 1 si bloc deja pousse une fois   */
    int blinkVisible;                       /* 1 si les blocs 5 sont actifs     */
    Snoopy snoopy;                          /* Donnees du personnage Snoopy     */
    Ball balls[MAX_BALLS];                  /* Tableau des balles du niveau     */
    int ballCount;                          /* Nombre de balles dans le niveau  */
    int paused;                             /* 1 si jeu en pause, 0 sinon       */
    int running;                            /* 1 si partie en cours, 0 sinon    */
} GameState;

/**
 * @brief Entree de tableau des meilleurs scores.
 */
typedef struct {
    char playerName[MAX_NAME_LEN];          /* Nom ou pseudo du joueur          */
    int score;                              /* Score total obtenu               */
    int levelReached;                       /* Dernier niveau atteint           */
} ScoreEntry;

#endif /* TYPES_H */
