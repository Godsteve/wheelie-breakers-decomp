#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
void CRaceCardMotion_Stop(void *motion);
void RacerDuel_StartBarrierEffect(RacerDuel *self, s16 type);
extern s16 lbl_803B11BA;

static inline void StopBarriers(RacerDuel *self, s32 type) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (self->barrierTypes[i] == type) {
            self->barrierTypes[i] = 0;
            CRaceCardMotion_Stop(self->barrierModels[i]);
        }
    }
}

/* Switches the barrier that stops the field monster from attacking on or off (effect 21). Several can overlap,
 * so they are counted. */
void RacerDuel_SetBarrier(RacerDuel *self, s32 enable) {
    if (enable) {
        self->barrierCount++;
        /* Flag 0x800000 = the monster may not attack. */
        self->flags |= 0x800000;
        RacerDuel_StartBarrierEffect(self, lbl_803B11BA);
        return;
    }
    self->barrierCount--;
    /* The last one has ended: remove the flag and the picture. */
    if (self->barrierCount <= 0) {
        self->barrierCount = 0;
        self->flags &= ~0x800000;
        StopBarriers(self, 2);
    }
}
