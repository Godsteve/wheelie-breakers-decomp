s32 fn_80038B28(void *duel);

/* Takes life from the monster without looking at its defence. A negative value heals it. Returns 0 when the
 * life has run out, otherwise 1. */
s32 RaceMonster_ReduceLife(RaceMonster *self, s32 damage) {
    s32 alive = 1;

    if ((self->life -= damage) <= 0) {
        self->life = 0;
        if (fn_80038B28(self->duel)) {
            /* Ask for the destruction (state 5); in state 2 the request has to wait in nextState. */
            if (self->state == 2) {
                self->nextState = 5;
            } else if (self->state < 5) {
                self->state = 5;
            }
        }
        alive = 0;
    }
    /* After healing, the maximum follows the life. */
    if (self->life > self->maxLife) {
        self->maxLife = self->life;
    }
    return alive;
}
