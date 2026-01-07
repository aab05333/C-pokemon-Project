#include "types.h"

/* ---------------- SIMPLE HELPERS ---------------- */

float getEff(int atkType, int defType) {
    if (defType < 0) return 1.0f;
    return typeChart[atkType][defType];
}

/* ---------------- RANDOM ASSIGN ---------------- */

void assignRandomMoves(Pokemon *p) {
    int used[MAX_MOVES] = {0};
    for (int i = 0; i < MOVES_PER_POKEMON; i++) {
        int r;
        do { r = rand() % MAX_MOVES; } while (used[r]);
        used[r] = 1;
        p->moves[i] = r;
    }
}

void setupPlayer(Player *pl, int num) {
    printf("Player %d name: ", num);
    scanf("%s", pl->name);

    int used[MAX_POKEMON] = {0};
    pl->currentIndex = 0;

    for (int i = 0; i < TEAM_SIZE; i++) {
        int r;
        do { r = rand() % MAX_POKEMON; } while (used[r]);
        used[r] = 1;

        pl->pokemons[i] = Pokemons[r];
        pl->pokemons[i].currentHP = pl->pokemons[i].maxHP;
        assignRandomMoves(&pl->pokemons[i]);
    }
}

/* ---------------- DAMAGE ---------------- */

void applyDamage(Pokemon *atk, Pokemon *def, int moveSlot) {
    Move *m = &Moves[atk->moves[moveSlot]];

    float atkStat = (m->category == PHYSICAL) ? atk->attack : atk->spAtk;
    float defStat = (m->category == PHYSICAL) ? def->defense : def->spDef;

    float mult =
        getEff(m->type, def->type1) *
        getEff(m->type, def->type2);

    float stab = (m->type == atk->type1 || m->type == atk->type2) ? 1.5f : 1.0f;

    int dmg = (int)(m->power * (atkStat / defStat) * mult * stab);
    if (dmg < 1) dmg = 1;

    def->currentHP -= dmg;
    if (def->currentHP < 0) def->currentHP = 0;

    printf("%s used %s! Damage: %d\n", atk->name, m->name, dmg);
}

/* ---------------- GAME ---------------- */

void game(void) {
    Player p1, p2;

    setupPlayer(&p1, 1);
    setupPlayer(&p2, 2);

    printf("\nBattle Start!\n");

    while (p1.pokemons[p1.currentIndex].currentHP > 0 &&
           p2.pokemons[p2.currentIndex].currentHP > 0) {

        Pokemon *a = &p1.pokemons[p1.currentIndex];
        Pokemon *b = &p2.pokemons[p2.currentIndex];

        applyDamage(a, b, rand() % MOVES_PER_POKEMON);
        if (b->currentHP > 0)
            applyDamage(b, a, rand() % MOVES_PER_POKEMON);
    }

    printf("\nGAME OVER\n");
    printf("%s wins!\n",
           p1.pokemons[p1.currentIndex].currentHP > 0 ? p1.name : p2.name);
}
