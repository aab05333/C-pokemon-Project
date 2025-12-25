/*
 * main.c - Entry point for Pokemon Battle Game
 * Computer Programming III - Final Project
 * 
 * This file only contains variable creation and function calls
 * as specified in the project requirements.
 */

#include "types.h"

int main(void) {
    /* Initialize game data from files */
    initialize();
    
    /* Start the game */
    game();
    
    return 0;
}
