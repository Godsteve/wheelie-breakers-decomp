void *RaceResource_GetEffectListEntry(void *resource, s32 index);
void RacerEffect_Stop(void *effect);
void RacerEffect_SetInfo(void *effect, void *info);
void RacerEffect_Start(void *effect);
void Anm_SetFrame(void *anm, f32 frame);

/* Starts the model effect number 10 of the race resources on the racer and moves the animation at +0x70 to
 * frame 1. */
void Racer_StartModelEffect(Racer *self) {
    void *info = RaceResource_GetEffectListEntry(self->resource, 10);
    void *anm;

    if (info != NULL) {
        RacerEffect_Stop(self->modelEffect);
        RacerEffect_SetInfo(self->modelEffect, info);
        RacerEffect_Start(self->modelEffect);
        self->modelEffectOn = 1;
    }
    anm = *(void **)self->unk70;
    if (anm != NULL) {
        Anm_SetFrame(anm, 1.0f);
    }
}
