/* game/race2/race_racer_effect_part3.c  0x8009E37C-0x8009E428. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

void Effect_AddToDraw(s32 arg0);
void RacerEffect_DrawEffects(RacerEffect *self);

/* 8009E37C size 0x3C likely: draws +10 model after start frame record+38 | live: ran only where expected */
typedef struct RacerEffectRecord {
    u8 unk0[2];
    s16 lastFrame; /* 0x2 */
    u8 unk4[4];
    s16 effectId[2]; /* 0x8 -1 none */
    u8 unkC[0x2C];
    s16 modelStart; /* 0x38 */
} RacerEffectRecord;
void Model_Draw(void *model, void *layer);

/* Draws the model of the racer effect, but only between its start frame and its last frame. */
void RacerEffect_DrawModel(RacerEffect *self, void *layer) {
#define RECORD ((RacerEffectRecord *) self->record)
    if (self->record != NULL && self->frame <= RECORD->lastFrame && self->model != NULL && self->frame > RECORD->modelStart) {
        Model_Draw(self->model, layer);
    }
}

/* 8009E3B8 size 0x70 proven: draws active effects */
/* Adds the two effects to the drawing list, if they are there and switched on. */
void RacerEffect_DrawEffects(RacerEffect *self) {
    RacerEffect *effectSlot;
    s32 effectNo;
    void *curEffect;

    effectNo = 0;
    effectSlot = self;
    do {
        curEffect = effectSlot->effect[0];
        if ((curEffect != NULL) && ((s32) self->effectOn[effectNo] != 0)) {
            Effect_AddToDraw((s32) curEffect);
        }
        effectNo += 1;
        effectSlot = (RacerEffect *)((s8 *)effectSlot + 4);
    } while (effectNo < 2);
}
