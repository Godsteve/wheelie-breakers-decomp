#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
void CRaceCardMotion_UpdateMatrix(void *motion, Mtx34f *mtx);
void RacerEffect_CalcEffects(void *effect, Mtx34f *mtx);

static inline void RacerDuel_UpdateBarrierModels(RacerDuel *self) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (self->barrierTypes[i] != 0) {
            CRaceCardMotion_UpdateMatrix(self->barrierModels[i], &self->barrierMtx[i]);
        }
    }
}

/* Moves the visible effects of the card game to their new places: model effect, both card effects and the
 * barriers. Each one only while it is switched on. */
void RacerDuel_UpdateEffectModels(RacerDuel *self) {
    if (self->unk2D4[0x18]) {
        RacerEffect_CalcEffects(self->modelEffect, &self->mtx2FC);
    }
    if (self->unk2D4[0x20]) {
        CRaceCardMotion_UpdateMatrix(self->magicEffects[0], &self->mtx32C);
    }
    if (self->unk2D4[0x22]) {
        CRaceCardMotion_UpdateMatrix(self->magicEffects[1], &self->mtx35C);
    }
    RacerDuel_UpdateBarrierModels(self);
}
