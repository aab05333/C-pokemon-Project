#ifndef TYPES_H
#define TYPES_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>


#define MAX_TYPES 10
#define MAX_MOVES 20
#define MAX_POKEMON 20
#define MOVES_PER_POKEMON 4
#define TEAM_SIZE 6


enum Category {
    PHYSICAL,
    SPECIAL
};


typedef struct {
    char name[32];
    int type;        /* type ID */
    int category;    /* PHYSICAL or SPECIAL */
    int power;
} Move;

typedef struct {
    char name[32];
    int maxHP;
    int currentHP;
    int attack;
    int defense;
    int spAtk;
    int spDef;
    int speed;
    int type1;   /* type ID */
    int type2;   /* type ID or -1 */
    int moves[MOVES_PER_POKEMON];
} Pokemon;

typedef struct {
    char name[32];
    Pokemon pokemons[TEAM_SIZE];
    int currentIndex;
} Player;


extern char typeName[MAX_TYPES][16];
extern float typeChart[MAX_TYPES][MAX_TYPES];

extern Move Moves[MAX_MOVES];
extern Pokemon Pokemons[MAX_POKEMON];



void initialize(void);
void game(void);

/* helpers */
int typeIdFromName(const char *name);
float getEff(int atkType, int defType);

#endif
