/* game/race2/race_racer_effect.c  0x8009DCD4-0x8009DE18. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

s32 *Effect_dtor(s32 *arg0, s32 arg1);
void *Model_dtor(void *arg0, s32 arg1);
void RacerEffect_SetFiles(s32 *arg0, s32 arg1);
void RacerEffect_SetInfo(RacerEffect *self, void *info);
RacerEffect *RacerEffect_ctor(RacerEffect *self);
void *RacerEffect_dtor(RacerEffect *self, s32 arg1);
void __dl__FPv(s32 arg0);

/* 8009DCD4 size 0x20 proven: clears 0x30 object */
RacerEffect *RacerEffect_ctor(RacerEffect *self) {
    self->record = NULL;
    self->effect[1] = NULL;
    self->effect[0] = NULL;
    self->model = NULL;
    self->effectOn[1] = 0;
    self->effectOn[0] = 0;
    return self;
}

/* 8009DCF4 size 0x88 proven: frees two effects */
void *RacerEffect_dtor(RacerEffect *self, s32 arg1) {
    void *temp_r3;
    void *temp_r3_2;

    if (self != NULL) {
        temp_r3 = self->effect[0];
        if (temp_r3 != NULL) {
            Effect_dtor((s32 *) temp_r3, 1);
            self->effect[0] = NULL;
        }
        temp_r3_2 = self->effect[1];
        if (temp_r3_2 != NULL) {
            Effect_dtor((s32 *) temp_r3_2, 1);
            self->effect[1] = NULL;
        }
        if (arg1 > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}

/* 8009DD7C size 0x8 likely: setter +0 (RaceFiles) | live: ran only where expected */
void RacerEffect_SetFiles(s32 *arg0, s32 arg1) {
    *arg0 = arg1;
}

/* 8009DD84 size 0x94 proven: releases current effects and stores MonsterInfo 0x104 style record */
/* Gives the racer effect a new record. Effects and model that belong to the old record are deleted first. */
void RacerEffect_SetInfo(RacerEffect *self, void *info) {
    void *model;
    void *effect;
    s32 i;
    RacerEffect *walk;

    if (self->record != NULL) {
        walk = self;
        i = 0;
        do {
            effect = walk->effect[0];
            if (effect != NULL) {
                Effect_dtor(effect, 1);
                walk->effect[0] = NULL;
            }
            i += 1;
            walk = (RacerEffect *)((u8 *)walk + 4);
        } while (i < 2);
        model = self->model;
        if (model != NULL) {
            Model_dtor(model, 1);
            self->model = NULL;
        }
        self->seHandle = 0;
    }
    self->record = info;
}
