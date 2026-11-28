#ifndef CONFIG_H
#define CONFIG_H

/* ========================================================================== */
/*                       CONSTANTES GENERALES DU JEU                          */
/* ========================================================================== */

#define NB_ROWS             10      /* Nombre de lignes de la matrice niveau  */
#define NB_COLS             20      /* Nombre de colonnes de la matrice       */
#define MAX_LEVELS          3       /* Nombre total de niveaux du jeu         */
#define INITIAL_LIVES       3       /* Nombre de vies initial du joueur       */
#define LEVEL_TIME_SEC      120     /* Temps imparti par niveau (en secondes) */
#define BIRDS_PER_LEVEL     4       /* Nombre d'oiseaux a recuperer par niv.  */
#define MAX_BALLS           4       /* Nombre maximum de balles simultanees   */

#define BALL_TICK_MS        260     /* Intervalle de deplacement des balles   */
#define BLINK_INTERVAL_MS   3000    /* Periode apparition/disparition bloc 5  */
#define FRAME_SLEEP_MS      25      /* Pause boucle principale (evite 100%CPU)*/

#define MAX_FILENAME_LEN    128     /* Longueur max d'un nom de fichier       */
#define MAX_PASSWORD_LEN    32      /* Longueur max d'un mot de passe         */
#define MAX_NAME_LEN        32      /* Longueur max du pseudo pour les scores */
#define MAX_SCORES_DISPLAY  10      /* Nombre de meilleurs scores affiches    */

#define LEVELS_DIR          "levels"
#define SAVES_DIR           "saves"
#define SCORES_FILE         "saves/scores.txt"

/* ========================================================================== */
/*                IDENTIFIANTS DES ELEMENTS DU DECOR (0 A 9)                  */
/* ========================================================================== */

#define TILE_EMPTY          0       /* Case vide traversable                  */
#define TILE_BREAKABLE      1       /* Bloc cassable (touche ESPACE)          */
#define TILE_PUSH_AUTO      2       /* Bloc poussable a deplacement auto      */
#define TILE_TRAP           3       /* Bloc piege (tue Snoopy au contact)     */
#define TILE_INVINCIBLE     4       /* Bloc invincible / mur infranchissable  */
#define TILE_BLINK          5       /* Bloc a apparition/disparition          */
#define TILE_PUSH_ONCE      6       /* Bloc a pousser d'une case (1 fois)     */
#define TILE_SNOOPY         7       /* Position initiale de Snoopy            */
#define TILE_BALL           8       /* Position initiale d'une balle          */
#define TILE_BIRD           9       /* Oiseau a recuperer                     */

/* ========================================================================== */
/*                SYMBOLES D'AFFICHAGE CONSOLE (UTF-8)                        */
/* ========================================================================== */

#define SYM_EMPTY           " "
#define SYM_BREAKABLE       "\xE2\x99\xA0"  /* ♠ */
#define SYM_PUSH_AUTO       "\xE2\x86\x92"  /* → */
#define SYM_TRAP            "\xE2\x99\xA3"  /* ♣ */
#define SYM_INVINCIBLE      "\xE2\x98\xBC"  /* ☼ */
#define SYM_BLINK_ON        "\xE2\x96\xA0"  /* ■ */
#define SYM_BLINK_OFF       "\xC2\xB7"      /* · */
#define SYM_PUSH_ONCE       "\xE2\x96\xAC"  /* ▬ */
#define SYM_PUSH_LOCKED     "\xE2\x96\xAE"  /* ▮ */
#define SYM_SNOOPY          "\xE2\x98\xBA"  /* ☺ */
#define SYM_BALL            "\xE2\x97\x8F"  /* ● */
#define SYM_BIRD            "\xE2\x99\xAB"  /* ♫ */

/* ========================================================================== */
/*                   CODES COULEURS CONSOLE WINDOWS                           */
/* ========================================================================== */

#define COL_BLACK           0
#define COL_BLUE            1
#define COL_GREEN           2
#define COL_CYAN            3
#define COL_RED             4
#define COL_MAGENTA         5
#define COL_YELLOW          6
#define COL_LIGHTGRAY       7
#define COL_DARKGRAY        8
#define COL_LIGHTBLUE       9
#define COL_LIGHTGREEN      10
#define COL_LIGHTCYAN       11
#define COL_LIGHTRED        12
#define COL_LIGHTMAGENTA    13
#define COL_LIGHTYELLOW     14
#define COL_WHITE           15

/* ========================================================================== */
/*                    CODES TOUCHES CLAVIER INTERNES                          */
/* ========================================================================== */

#define KEY_NONE            0
#define KEY_UP              1001
#define KEY_DOWN            1002
#define KEY_LEFT            1003
#define KEY_RIGHT           1004
#define KEY_BREAK           1005    /* Espace : casser un bloc adjacent       */
#define KEY_PAUSE           1006    /* 'p' / 'P' : mettre en pause            */
#define KEY_SAVE            1007    /* 's' / 'S' : sauvegarder et quitter     */
#define KEY_QUIT            1008    /* 'q' / 'Q' / ESC : quitter la partie    */

#endif /* CONFIG_H */
