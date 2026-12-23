s32 fn_80038B28(void *duel);
typedef struct MonsterCard { u8 unk0[6]; s16 life; } MonsterCard;

/* Lets the monster take battle damage and returns damage minus its defence value. At 0 life its destruction is
 * requested. Returns 0 when there is no monster. */
s32 RaceMonster_ApplyDamage(RaceMonster *self, s32 damage) {
    s32 excess;
    s16 oldLife;
    s32 halfLife;

    if (self->cardId < 0) {
        return 0;
    }
    self->lastDamage = -damage;
    excess = damage - self->defense;
    oldLife = self->life;
    /* Tell the duel when this hit takes the life from above half to below half. */
    halfLife = ((MonsterCard *)self->card)->life / 2;
    if (halfLife < oldLife && halfLife > oldLife + self->lastDamage) {
        RacerDuel_CountMonsterDamage(self->duel);
    }
    if ((self->life += self->lastDamage) <= 0) {
        self->life = 0;
        /* Life has just run out: ask for the destruction (state 5). */
        if (oldLife > 0 && fn_80038B28(self->duel)) {
            self->flags |= 8;
            /* In state 2 the request has to wait in nextState. */
            if (self->state == 2 || (self->prevAction != NULL && self->prevState == 2)) {
                self->nextState = 5;
            } else if (self->state < 5) {
                self->state = 5;
            }
        }
    }
    return excess;
}
