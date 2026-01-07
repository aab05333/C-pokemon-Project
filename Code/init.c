/*
 * init.c - File I/O initialization functions
 * Reads types.txt, moves.txt, and pokemon.txt to populate global arrays
 */

#include "types.h"

/* ==================== GLOBAL ARRAY DEFINITIONS ==================== */

Type Types[MAX_TYPES];
Move Moves[MAX_MOVES];
Pokemon Pokemons[MAX_POKEMON];

/* ==================== INITIALIZATION FUNCTIONS ==================== */

/*
 * initializeTypes - Read types.txt and populate Types array
 * 
 * File format:
 * Line 1: Type name (e.g., "Fire")
 * Lines 2-19: "DefenderType Multiplier" (e.g., "Water 0.5")
 * This pattern repeats for all 18 types
 */
void initializeTypes(void) {
    FILE *file = fopen("../types.txt", "r");
    if (file == NULL) {
        printf("Error222: Cannot open types.txt\n");
        exit(1);
    }
    
    int typeIndex = 0;
    char line[100];
    
    while (typeIndex < MAX_TYPES && fgets(line, sizeof(line), file) != NULL) {
        /* Remove newline character */
        line[strcspn(line, "\n")] = '\0';
        
        /* First line is the type name */
        strcpy(Types[typeIndex].name, line);
        strcpy(Types[typeIndex].effects[0].atkName, line);
        
        /* Read the 18 type effects */
        for (int i = 0; i < MAX_TYPES; i++) {
            if (fgets(line, sizeof(line), file) == NULL) {
                break;
            }
            line[strcspn(line, "\n")] = '\0';
            
            /* Parse "DefenderType Multiplier" */
            char defType[MAX_TYPE_LENGTH];
            float multiplier;
            sscanf(line, "%s %f", defType, &multiplier);
            
            strcpy(Types[typeIndex].effects[i].atkName, Types[typeIndex].name);
            strcpy(Types[typeIndex].effects[i].defName, defType);
            Types[typeIndex].effects[i].multiplier = multiplier;
        }
        
        typeIndex++;
    }
    
    fclose(file);
    printf("Loaded %d types.\n", typeIndex);
}

/*
 * initializeMoves - Read moves.txt and populate Moves array
 * 
 * File format: "Name Type Category Power"
 * Example: "Pound Normal Physical 40.0"
 */
void initializeMoves(void) {
    FILE *file = fopen("../moves.txt", "r");
    if (file == NULL) {
        printf("Error: Cannot open moves.txt\n");
        exit(1);
    }
    
    int moveIndex = 0;
    char line[200];
    
    while (moveIndex < MAX_MOVES && fgets(line, sizeof(line), file) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        
        char name[MAX_NAME_LENGTH];
        char type[MAX_TYPE_LENGTH];
        char category[20];
        float power;
        
        /* Parse move data */
        sscanf(line, "%s %s %s %f", name, type, category, &power);
        
        strcpy(Moves[moveIndex].name, name);
        strcpy(Moves[moveIndex].type, type);
        Moves[moveIndex].power = power;
        
        /* Set category based on string */
        if (strcmp(category, "Physical") == 0) {
            Moves[moveIndex].category = Physical;
        } else {
            Moves[moveIndex].category = Special;
        }
        
        moveIndex++;
    }
    
    fclose(file);
    printf("Loaded %d moves.\n", moveIndex);
}

/*
 * initializePokemons - Read pokemon.txt and populate Pokemons array
 * 
 * File format: "Name Type1 Type2 HP Atk Def SpAtk SpDef Speed"
 * Example: "Charmander Fire - 39 52 43 60 50 65"
 * Note: "-" means no second type, stored as "None"
 */
void initializePokemons(void) {
    FILE *file = fopen("../pokemon.txt", "r");
    if (file == NULL) {
        printf("Error: Cannot open pokemon.txt\n");
        exit(1);
    }
    
    int pokemonIndex = 0;
    char line[200];
    
    while (pokemonIndex < MAX_POKEMON && fgets(line, sizeof(line), file) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        
        char name[MAX_NAME_LENGTH];
        char type1[MAX_TYPE_LENGTH];
        char type2[MAX_TYPE_LENGTH];
        int hp, atk, def, spAtk, spDef, speed;
        
        /* Parse Pokemon data */
        sscanf(line, "%s %s %s %d %d %d %d %d %d", 
               name, type1, type2, &hp, &atk, &def, &spAtk, &spDef, &speed);
        
        strcpy(Pokemons[pokemonIndex].name, name);
        strcpy(Pokemons[pokemonIndex].types[0], type1);
        
        /* Convert "-" to "None" for single-type Pokemon */
        if (strcmp(type2, "-") == 0) {
            strcpy(Pokemons[pokemonIndex].types[1], "None");
        } else {
            strcpy(Pokemons[pokemonIndex].types[1], type2);
        }
        
        Pokemons[pokemonIndex].maxHP = hp;
        Pokemons[pokemonIndex].currentHP = hp;  /* Start with full HP */
        Pokemons[pokemonIndex].attack = atk;
        Pokemons[pokemonIndex].defense = def;
        Pokemons[pokemonIndex].spAtk = spAtk;
        Pokemons[pokemonIndex].spDef = spDef;
        Pokemons[pokemonIndex].speed = speed;
        
        /* Initialize moves to -1 (no moves assigned yet) */
        for (int i = 0; i < MOVES_PER_POKEMON; i++) {
            Pokemons[pokemonIndex].moves[i] = -1;
        }
        
        pokemonIndex++;
    }
    
    fclose(file);
    printf("Loaded %d Pokemon.\n", pokemonIndex);
}

/*
 * initialize - Main initialization function
 * Seeds random number generator and loads all data files
 */
void initialize(void) {
    printf("=== Pokemon Battle Game ===\n");
    printf("Loading game data...\n\n");
    
    /* Seed random number generator */
    srand((unsigned int)time(NULL));
    
    /* Load all data from files */
    initializeTypes();
    initializeMoves();
    initializePokemons();
    
    printf("\nGame data loaded successfully!\n\n");
}
