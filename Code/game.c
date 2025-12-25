/*
 * game.c - Game logic and battle system
 * Handles player setup, rounds, and damage calculation
 */

#include "types.h"

/* ==================== HELPER FUNCTIONS ==================== */

/*
 * getTypeEffectiveness - Find damage multiplier for attacker type vs defender type
 * Returns 1.0 if type not found or defender type is "None"
 */
float getTypeEffectiveness(char *attackerType, char *defenderType) {
    /* "None" type takes normal damage */
    if (strcmp(defenderType, "None") == 0) {
        return 1.0f;
    }
    
    /* Find the attacker type in Types array */
    for (int i = 0; i < MAX_TYPES; i++) {
        if (strcmp(Types[i].name, attackerType) == 0) {
            /* Find the defender type in effects array */
            for (int j = 0; j < MAX_TYPES; j++) {
                if (strcmp(Types[i].effects[j].defName, defenderType) == 0) {
                    return Types[i].effects[j].multiplier;
                }
            }
        }
    }
    
    return 1.0f;  /* Default: normal effectiveness */
}

/*
 * isMoveDuplicate - Check if move index already exists in Pokemon's moves
 */
int isMoveDuplicate(Pokemon *pokemon, int moveIndex) {
    for (int i = 0; i < MOVES_PER_POKEMON; i++) {
        if (pokemon->moves[i] == moveIndex) {
            return 1;  /* Duplicate found */
        }
    }
    return 0;  /* Not a duplicate */
}

/*
 * isPokemonDuplicate - Check if Pokemon index already in player's team
 */
int isPokemonDuplicate(Player *player, int pokemonIndex) {
    for (int i = 0; i < TEAM_SIZE; i++) {
        if (strcmp(player->pokemons[i].name, Pokemons[pokemonIndex].name) == 0) {
            return 1;  /* Duplicate found */
        }
    }
    return 0;  /* Not a duplicate */
}

/*
 * assignRandomMoves - Assign 4 random unique moves to a Pokemon
 */
void assignRandomMoves(Pokemon *pokemon) {
    int movesAssigned = 0;
    
    while (movesAssigned < MOVES_PER_POKEMON) {
        int randomIndex = rand() % MAX_MOVES;
        
        /* Check if this move is already assigned */
        if (!isMoveDuplicate(pokemon, randomIndex)) {
            pokemon->moves[movesAssigned] = randomIndex;
            movesAssigned++;
        }
    }
}

/*
 * setupPlayer - Get player name and assign 6 random unique Pokemon
 */
void setupPlayer(Player *player, int playerNumber) {
    printf("Player %d, enter your name: ", playerNumber);
    scanf("%s", player->name);
    
    player->currentIndex = 0;
    
    /* Clear team first */
    for (int i = 0; i < TEAM_SIZE; i++) {
        strcpy(player->pokemons[i].name, "");
    }
    
    /* Assign 6 random unique Pokemon */
    int pokemonsAssigned = 0;
    
    while (pokemonsAssigned < TEAM_SIZE) {
        int randomIndex = rand() % MAX_POKEMON;
        
        /* Check if this Pokemon is already in team */
        if (!isPokemonDuplicate(player, randomIndex)) {
            /* Copy Pokemon data */
            player->pokemons[pokemonsAssigned] = Pokemons[randomIndex];
            
            /* Reset HP to max */
            player->pokemons[pokemonsAssigned].currentHP = 
                player->pokemons[pokemonsAssigned].maxHP;
            
            /* Assign 4 random moves */
            assignRandomMoves(&player->pokemons[pokemonsAssigned]);
            
            pokemonsAssigned++;
        }
    }
    
    printf("\n%s's team:\n", player->name);
    for (int i = 0; i < TEAM_SIZE; i++) {
        printf("  %d. %s (HP: %d, Types: %s/%s)\n", 
               i + 1,
               player->pokemons[i].name,
               player->pokemons[i].maxHP,
               player->pokemons[i].types[0],
               player->pokemons[i].types[1]);
    }
    printf("\n");
}

/*
 * displayPokemonStatus - Show current Pokemon's HP and moves
 */
void displayPokemonStatus(Player *player) {
    Pokemon *current = &player->pokemons[player->currentIndex];
    
    printf("\n%s's %s (HP: %d/%d)\n", 
           player->name, 
           current->name,
           current->currentHP,
           current->maxHP);
    
    printf("Moves:\n");
    for (int i = 0; i < MOVES_PER_POKEMON; i++) {
        int moveIdx = current->moves[i];
        printf("  %d. %s (Type: %s, Power: %.0f)\n",
               i + 1,
               Moves[moveIdx].name,
               Moves[moveIdx].type,
               Moves[moveIdx].power);
    }
}

/*
 * selectMove - Let player choose a move (1-4)
 */
int selectMove(Player *player) {
    int choice;
    
    displayPokemonStatus(player);
    
    printf("\nSelect a move (1-4): ");
    scanf("%d", &choice);
    
    while (choice < 1 || choice > 4) {
        printf("Invalid choice. Select a move (1-4): ");
        scanf("%d", &choice);
    }
    
    return choice - 1;  /* Return 0-based index */
}

/*
 * selectPokemon - Let player choose a Pokemon to switch to
 */
int selectPokemon(Player *player) {
    int choice;
    
    printf("\nAvailable Pokemon:\n");
    for (int i = 0; i < TEAM_SIZE; i++) {
        if (player->pokemons[i].currentHP > 0) {
            printf("  %d. %s (HP: %d/%d)\n",
                   i + 1,
                   player->pokemons[i].name,
                   player->pokemons[i].currentHP,
                   player->pokemons[i].maxHP);
        } else {
            printf("  %d. %s (FAINTED)\n",
                   i + 1,
                   player->pokemons[i].name);
        }
    }
    
    printf("\nSelect a Pokemon (1-6): ");
    scanf("%d", &choice);
    
    while (choice < 1 || choice > 6 || 
           player->pokemons[choice - 1].currentHP <= 0 ||
           choice - 1 == player->currentIndex) {
        if (choice >= 1 && choice <= 6 && player->pokemons[choice - 1].currentHP <= 0) {
            printf("That Pokemon has fainted! Choose another: ");
        } else if (choice - 1 == player->currentIndex) {
            printf("That Pokemon is already in battle! Choose another: ");
        } else {
            printf("Invalid choice. Select a Pokemon (1-6): ");
        }
        scanf("%d", &choice);
    }
    
    return choice - 1;
}

/*
 * hasAlivePokemon - Check if player has any Pokemon with HP > 0
 */
int hasAlivePokemon(Player *player) {
    for (int i = 0; i < TEAM_SIZE; i++) {
        if (player->pokemons[i].currentHP > 0) {
            return 1;
        }
    }
    return 0;
}

/*
 * forceSwitch - Force player to switch after Pokemon faints
 */
void forceSwitch(Player *player) {
    if (!hasAlivePokemon(player)) {
        return;  /* No Pokemon left */
    }
    
    printf("\n%s's %s has fainted!\n", 
           player->name,
           player->pokemons[player->currentIndex].name);
    
    printf("Choose a new Pokemon:\n");
    player->currentIndex = selectPokemon(player);
    
    printf("%s sends out %s!\n",
           player->name,
           player->pokemons[player->currentIndex].name);
}

/* ==================== MAIN GAME FUNCTIONS ==================== */

/*
 * applyDamage - Calculate and apply damage from attacker to defender
 * 
 * Formula: damage = power × (attack/defense) × typeEffect1 × typeEffect2 × STAB
 */
void applyDamage(Pokemon *attacker, Pokemon *defender, int moveIndex) {
    Move *move = &Moves[moveIndex];
    
    /* Get attack and defense stats based on move category */
    float attackStat, defenseStat;
    if (move->category == Physical) {
        attackStat = (float)attacker->attack;
        defenseStat = (float)defender->defense;
    } else {
        attackStat = (float)attacker->spAtk;
        defenseStat = (float)defender->spDef;
    }
    
    /* Calculate type effectiveness against both defender types */
    float typeEffect1 = getTypeEffectiveness(move->type, defender->types[0]);
    float typeEffect2 = getTypeEffectiveness(move->type, defender->types[1]);
    
    /* Calculate STAB (Same Type Attack Bonus) */
    float stab = 1.0f;
    if (strcmp(move->type, attacker->types[0]) == 0 ||
        strcmp(move->type, attacker->types[1]) == 0) {
        stab = 1.5f;
    }
    
    /* Calculate final damage */
    float damage = move->power * (attackStat / defenseStat) * 
                   typeEffect1 * typeEffect2 * stab;
    
    int damageInt = (int)damage;
    if (damageInt < 1) {
        damageInt = 1;  /* Minimum 1 damage */
    }
    
    /* Apply damage */
    defender->currentHP -= damageInt;
    if (defender->currentHP < 0) {
        defender->currentHP = 0;
    }
    
    /* Print battle message */
    printf("\n%s used %s!\n", attacker->name, move->name);
    
    /* Print effectiveness message */
    float totalEffect = typeEffect1 * typeEffect2;
    if (totalEffect > 1.0f) {
        printf("It's super effective!\n");
    } else if (totalEffect < 1.0f && totalEffect > 0.0f) {
        printf("It's not very effective...\n");
    } else if (totalEffect == 0.0f) {
        printf("It has no effect!\n");
    }
    
    printf("%s took %d damage! (HP: %d/%d)\n", 
           defender->name, damageInt, 
           defender->currentHP, defender->maxHP);
}

/*
 * round - Execute one round of battle
 * Each player chooses action, then attacks happen based on speed
 */
void playRound(Player *player1, Player *player2) {
    Pokemon *poke1 = &player1->pokemons[player1->currentIndex];
    Pokemon *poke2 = &player2->pokemons[player2->currentIndex];
    
    int action1, action2;
    int move1 = -1, move2 = -1;
    int switch1 = -1, switch2 = -1;
    
    /* Player 1's turn */
    printf("\n========================================\n");
    printf("%s's turn (%s, HP: %d/%d)\n", 
           player1->name, poke1->name, poke1->currentHP, poke1->maxHP);
    printf("1 - Attack\n");
    printf("2 - Change Pokemon\n");
    printf("Choose action: ");
    scanf("%d", &action1);
    
    while (action1 < 1 || action1 > 2) {
        printf("Invalid choice. Choose action (1-2): ");
        scanf("%d", &action1);
    }
    
    if (action1 == 1) {
        move1 = selectMove(player1);
    } else {
        switch1 = selectPokemon(player1);
    }
    
    /* Player 2's turn */
    printf("\n========================================\n");
    printf("%s's turn (%s, HP: %d/%d)\n", 
           player2->name, poke2->name, poke2->currentHP, poke2->maxHP);
    printf("1 - Attack\n");
    printf("2 - Change Pokemon\n");
    printf("Choose action: ");
    scanf("%d", &action2);
    
    while (action2 < 1 || action2 > 2) {
        printf("Invalid choice. Choose action (1-2): ");
        scanf("%d", &action2);
    }
    
    if (action2 == 1) {
        move2 = selectMove(player2);
    } else {
        switch2 = selectPokemon(player2);
    }
    
    /* Execute actions */
    printf("\n========================================\n");
    printf("Battle!\n");
    
    /* Handle switches first */
    if (switch1 >= 0) {
        player1->currentIndex = switch1;
        poke1 = &player1->pokemons[player1->currentIndex];
        printf("%s switched to %s!\n", player1->name, poke1->name);
    }
    
    if (switch2 >= 0) {
        player2->currentIndex = switch2;
        poke2 = &player2->pokemons[player2->currentIndex];
        printf("%s switched to %s!\n", player2->name, poke2->name);
    }
    
    /* Handle attacks based on speed */
    if (move1 >= 0 && move2 >= 0) {
        /* Both players attack - faster goes first */
        if (poke1->speed >= poke2->speed) {
            /* Player 1 attacks first */
            applyDamage(poke1, poke2, poke1->moves[move1]);
            
            /* Check if Pokemon 2 fainted */
            if (poke2->currentHP <= 0) {
                forceSwitch(player2);
            } else {
                /* Pokemon 2 can still attack */
                applyDamage(poke2, poke1, poke2->moves[move2]);
                if (poke1->currentHP <= 0) {
                    forceSwitch(player1);
                }
            }
        } else {
            /* Player 2 attacks first */
            applyDamage(poke2, poke1, poke2->moves[move2]);
            
            /* Check if Pokemon 1 fainted */
            if (poke1->currentHP <= 0) {
                forceSwitch(player1);
            } else {
                /* Pokemon 1 can still attack */
                applyDamage(poke1, poke2, poke1->moves[move1]);
                if (poke2->currentHP <= 0) {
                    forceSwitch(player2);
                }
            }
        }
    } else if (move1 >= 0) {
        /* Only player 1 attacks */
        applyDamage(poke1, poke2, poke1->moves[move1]);
        if (poke2->currentHP <= 0) {
            forceSwitch(player2);
        }
    } else if (move2 >= 0) {
        /* Only player 2 attacks */
        applyDamage(poke2, poke1, poke2->moves[move2]);
        if (poke1->currentHP <= 0) {
            forceSwitch(player1);
        }
    }
}

/*
 * game - Main game function
 * Sets up players, runs rounds until someone wins
 */
void game(void) {
    Player player1, player2;
    
    printf("========================================\n");
    printf("       POKEMON BATTLE GAME\n");
    printf("========================================\n\n");
    
    /* Setup both players */
    setupPlayer(&player1, 1);
    setupPlayer(&player2, 2);
    
    printf("========================================\n");
    printf("Let the battle begin!\n");
    printf("%s vs %s\n", player1.name, player2.name);
    printf("========================================\n");
    
    printf("\n%s sends out %s!\n", 
           player1.name, player1.pokemons[0].name);
    printf("%s sends out %s!\n", 
           player2.name, player2.pokemons[0].name);
    
    /* Main game loop */
    while (hasAlivePokemon(&player1) && hasAlivePokemon(&player2)) {
        playRound(&player1, &player2);
    }
    
    /* Announce winner */
    printf("\n========================================\n");
    printf("GAME OVER!\n");
    printf("========================================\n");
    
    if (hasAlivePokemon(&player1)) {
        printf("%s wins the battle!\n", player1.name);
    } else {
        printf("%s wins the battle!\n", player2.name);
    }
    
    printf("Thanks for playing!\n");
}
