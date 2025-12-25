/*
 * types.h - Struct definitions and global arrays for Pokemon Battle Game
 * Computer Programming III - Final Project
 */

#ifndef TYPES_H
#define TYPES_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* ==================== CONSTANTS ==================== */

#define MAX_TYPES 18
#define MAX_MOVES 486
#define MAX_POKEMON 1015
#define MAX_NAME_LENGTH 50
#define MAX_TYPE_LENGTH 20
#define TEAM_SIZE 6
#define MOVES_PER_POKEMON 4

/* ==================== ENUMS ==================== */

/* Move category: Physical uses Attack/Defense, Special uses SpAtk/SpDef */
typedef enum {
    Physical = 0,
    Special = 1
} MoveCategory;

/* ==================== STRUCTS ==================== */

/* Type effectiveness: how much damage atkType deals to defType */
typedef struct {
    char atkName[MAX_TYPE_LENGTH];  /* Attacking type name */
    char defName[MAX_TYPE_LENGTH];  /* Defending type name */
    float multiplier;               /* Damage multiplier (0, 0.5, 1, 2) */
} TypeEffect;

/* A Pokemon type with its effectiveness against all 18 types */
typedef struct {
    char name[MAX_TYPE_LENGTH];     /* Type name (Fire, Water, etc.) */
    TypeEffect effects[MAX_TYPES];  /* Effectiveness vs each type */
} Type;

/* A move that Pokemon can use in battle */
typedef struct {
    char name[MAX_NAME_LENGTH];     /* Move name */
    char type[MAX_TYPE_LENGTH];     /* Type of the move */
    MoveCategory category;          /* Physical or Special */
    float power;                    /* Base power of the move */
} Move;

/* A Pokemon with stats and moves */
typedef struct {
    char name[MAX_NAME_LENGTH];             /* Pokemon name */
    char types[2][MAX_TYPE_LENGTH];         /* Up to 2 types, "None" if single type */
    int maxHP;                              /* Maximum HP */
    int currentHP;                          /* Current HP (starts equal to maxHP) */
    int attack;                             /* Attack stat (Physical moves) */
    int defense;                            /* Defense stat (Physical moves) */
    int spAtk;                              /* Special Attack stat */
    int spDef;                              /* Special Defense stat */
    int speed;                              /* Speed stat (determines turn order) */
    int moves[MOVES_PER_POKEMON];           /* Indices into Moves array */
} Pokemon;

/* A player with a team of Pokemon */
typedef struct {
    char name[MAX_NAME_LENGTH];             /* Player name */
    Pokemon pokemons[TEAM_SIZE];            /* Team of 6 Pokemon */
    int currentIndex;                       /* Index of currently active Pokemon */
} Player;

/* ==================== GLOBAL ARRAYS ==================== */

/* These are declared extern here and defined in init.c */
extern Type Types[MAX_TYPES];
extern Move Moves[MAX_MOVES];
extern Pokemon Pokemons[MAX_POKEMON];

/* ==================== FUNCTION PROTOTYPES ==================== */

/* Initialization functions (init.c) */
void initialize(void);
void initializeTypes(void);
void initializeMoves(void);
void initializePokemons(void);

/* Game logic functions (game.c) */
void game(void);
void playRound(Player *player1, Player *player2);
void applyDamage(Pokemon *attacker, Pokemon *defender, int moveIndex);

#endif /* TYPES_H */
