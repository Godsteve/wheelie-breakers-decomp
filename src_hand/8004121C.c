s16 Racer_GetMonsterAttack(void *racer);

/* Returns the attack of the strongest monster in the race, or 0 when there is none. */
s16 RaceManager_GetMaxMonsterAttack(RaceManager *self) {
    s16 maxAttack = 0;
    s16 attack;
    s32 i;

    for (i = 0; i < self->racerCount; i++) {
        attack = Racer_GetMonsterAttack(self->racers[i]);
        if (attack > maxAttack) {
            maxAttack = attack;
        }
    }
    return maxAttack;
}
