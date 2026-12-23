typedef struct BikeParam { u8 unk0[0x38]; s16 wheelType; } BikeParam;
typedef struct RacerTail { u8 unk0[0x5C4]; s32 delay; u8 delayDone; } RacerTail;
void ModelGroup_Draw(void *group, SceneLayer *layer, Mtx34f *mtx);
void fn_80032E8C(RacerDuel *duel);
void RaceMonster_SetupDraw(void *monster, SceneLayer *layer, SceneLayer *effectLayer, SceneLayer *layer3);
void Model_DrawMtx(Model *model, SceneLayer *layer, Mtx34f *mtx, Vec3f *scale);
void RacerEffect_DrawModel(void *effect, SceneLayer *layer);

/* Adds the racer to the scene layers: bike and rider models, monster, shadows and the model effect. Effects
 * made of particles are added in Racer_DrawEffects. */
void Racer_Draw(Racer *self, SceneLayer *layer, SceneLayer *effectLayer, SceneLayer *layer3) {
    s32 count;
    s32 i;

    /* Flag 0x10000000: the racer is not drawn at all. */
    if (self->flags & 0x10000000) {
        return;
    }
    ModelGroup_Draw(self->effect74, layer, &self->mtx3FC);
    /* Flag 0x20000000: the bike (effect38, effect3C) and the monster are hidden; the rider (effect74) is still drawn. */
    if (!(self->flags & 0x20000000)) {
        ModelGroup_Draw(self->effect38, layer, &self->mtx3CC);
        if (self->effect3C != NULL) {
            ModelGroup_Draw(self->effect3C, effectLayer, &self->mtx3CC);
        }
    }
    if (!(self->flags & 0x20000000)) {
        fn_80032E8C(self->duel);
        RaceMonster_SetupDraw(self->monster, layer, effectLayer, layer3);
        /* The shadow is made of five models for wheel type 2 and of three for the others. */
        count = 3;
        if (((BikeParam *)self->bikeParam)->wheelType == 2) {
            count = 5;
        }
        for (i = 0; i < count; i++) {
            Model_DrawMtx(self->models178[i], effectLayer, &self->mtx18C[i], NULL);
        }
    }
    if (self->modelEffectOn) {
        RacerEffect_DrawModel(self->modelEffect, effectLayer);
    }
    /* A countdown of drawn frames; when it ends, delayDone is set. */
    if (((RacerTail *)self)->delay > 0) {
        if (--((RacerTail *)self)->delay == 0) {
            ((RacerTail *)self)->delayDone = 1;
        }
    }
}
