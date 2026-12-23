/* Puts the effects of the racer into the draw list: tyre effects, boost flames, the model effect, card effects
 * and monster effects. */
void Racer_DrawEffects(Racer *self) {
    Effect *tireEffect;
    Effect *boostEffect;
    Racer *tireWalk;
    Racer *boostWalk;
    s32 i;
    s32 j;

    i = 0;
    /* The pointer moves on by 4 bytes per round, so [0] is always the next of the three tyre effects. */
    tireWalk = self;
    do {
        tireEffect = tireWalk->tireEffects[0];
        if (tireEffect != NULL) {
            Effect_AddToDraw(tireEffect);
        }
        i += 1;
        tireWalk = (Racer *)((s8 *)tireWalk + 4);
    } while (i < 3);
    /* Flag 0x10000 = boost is on: draw its seven effects the same way. */
    if (self->flags & 0x10000) {
        boostWalk = self;
        j = 0;
        do {
            boostEffect = boostWalk->effects29C[0];
            if (boostEffect != NULL) {
                Effect_AddToDraw(boostEffect);
            }
            j += 1;
            boostWalk = (Racer *)((s8 *)boostWalk + 4);
        } while (j < 7);
    }
    if ((s32) self->modelEffectOn != 0) {
        RacerEffect_DrawEffects(self->modelEffect);
    }
    RacerDuel_Draw(self->duel);
    RaceMonster_DrawEffects(self->monster);
}
