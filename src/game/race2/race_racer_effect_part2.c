/* game/race2/race_racer_effect_part2.c  0x8009DEBC-0x8009DF54. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

s32 *Effect_dtor(s32 *arg0, s32 arg1);
void *Model_dtor(void *arg0, s32 arg1);
void RacerEffect_Stop(RacerEffect *self);

/* 8009DEBC size 0x98 proven: releases effects and model */
/* Stops the racer effect: deletes its effects and its model. */
void RacerEffect_Stop(RacerEffect *self) {
    RacerEffect *effectSlot;
    s32 effectNo;
    void *oldEffect;
    void *oldModel;

    effectNo = 0;
    effectSlot = self;
    do {
        oldEffect = effectSlot->effect[0];
        if (oldEffect != NULL) {
            Effect_dtor((s32 *) oldEffect, 1);
            effectSlot->effect[0] = NULL;
        }
        effectNo += 1;
        effectSlot = (RacerEffect *)((s8 *)effectSlot + 4);
    } while (effectNo < 2);
    oldModel = self->model;
    if (oldModel != NULL) {
        Model_dtor(oldModel, 1);
        self->model = NULL;
    }
    self->seHandle = 0;
}
