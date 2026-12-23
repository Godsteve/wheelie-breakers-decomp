extern SceneManager *g_sceneManager;
SceneLayer *SceneManager_GetLayer(SceneManager *manager, s32 index);
void RacerEffect_DrawModel(void *effect, SceneLayer *layer);
void RacerEffect_DrawEffects(void *effect);
void CRaceCardMotion_DrawModel(void *motion, SceneLayer *layer);
void CRaceCardMotion_DrawEffects(void *motion);
u32 Racer_GetFlags(Racer *racer);
void Effect_AddToDraw2D(Effect *effect);

/* Draws the effects of the card game: model effect, both card effects and barriers go to layer 20. */
void RacerDuel_Draw(RacerDuel *self) {
    SceneLayer *layer = SceneManager_GetLayer(g_sceneManager, 20);
    s32 i;

    if (self->unk2D4[0x18]) {
        RacerEffect_DrawModel(self->modelEffect, layer);
        RacerEffect_DrawEffects(self->modelEffect);
    }
    if (self->unk2D4[0x20]) {
        CRaceCardMotion_DrawModel(self->magicEffects[0], layer);
        CRaceCardMotion_DrawEffects(self->magicEffects[0]);
    }
    if (self->unk2D4[0x22]) {
        CRaceCardMotion_DrawModel(self->magicEffects[1], layer);
        CRaceCardMotion_DrawEffects(self->magicEffects[1]);
    }
    for (i = 0; i < 2; i++) {
        if (self->barrierTypes[i] != 0) {
            CRaceCardMotion_DrawModel(self->barrierModels[i], layer);
            CRaceCardMotion_DrawEffects(self->barrierModels[i]);
        }
    }
    /* The 2D effect on the screen is hidden while the player looks back (flag 0x1000). */
    if (self->effect != NULL && !(Racer_GetFlags(self->racer) & 0x1000)) {
        Effect_AddToDraw2D(self->effect);
    }
}
