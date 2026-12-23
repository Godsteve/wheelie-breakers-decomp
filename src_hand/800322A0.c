void RacerEffect_dtor(void *self, s16 inCharge);
void CRaceCardMotion_dtor(void *self, s16 inCharge);
void *Effect_dtor(Effect *self, s16 inCharge);
void Mtx34_dtor(Mtx34f *self, s16 inCharge);
void __destroy_arr(void *array, void *dtor, u32 size, u32 count);
void __dl__FPv(void *p);

/* Destructor of the card game state: frees the effect objects and barriers. The object itself is freed when
 * inCharge is above 0. */
RacerDuel *RacerDuel_dtor(RacerDuel *self, s16 inCharge) {
    s32 i;

    if (self != NULL) {
        if (self->modelEffect != NULL) {
            RacerEffect_dtor(self->modelEffect, 1);
            self->modelEffect = NULL;
        }
        if (self->magicEffects[0] != NULL) {
            CRaceCardMotion_dtor(self->magicEffects[0], 1);
            self->magicEffects[0] = NULL;
        }
        if (self->magicEffects[1] != NULL) {
            CRaceCardMotion_dtor(self->magicEffects[1], 1);
            self->magicEffects[1] = NULL;
        }
        for (i = 0; i < 2; i++) {
            if (self->barrierModels[i] != NULL) {
                CRaceCardMotion_dtor(self->barrierModels[i], 1);
                self->barrierModels[i] = NULL;
            }
        }
        if (self->effect != NULL) {
            Effect_dtor(self->effect, 1);
            self->effect = NULL;
        }
        __destroy_arr(self->barrierMtx, Mtx34_dtor, sizeof(Mtx34f), 2);
        Mtx34_dtor(&self->mtx35C, -1);
        Mtx34_dtor(&self->mtx32C, -1);
        Mtx34_dtor(&self->mtx2FC, -1);
        if (inCharge > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
