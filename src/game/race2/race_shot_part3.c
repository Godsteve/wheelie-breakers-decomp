/* game/race2/race_shot_part3.c  0x8009B124-0x8009B1B4. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

void Effect_AddToDraw(s32 arg0);
void Model_DrawMtx(void *model, void *layer, void *mtx, Vec3f *scale);
void Shot_DrawEffect(Shot *self);
void Shot_DrawModel(Shot *self, void *layer);
s32 Shot_IsFree(Shot *self);
void Shot_Kill(Shot *self);
void Shot_Release(Shot *self);

/* 8009B124 size 0x34 proven: tail-calls Model_Draw with +60 matrix, +90 scale */
/* Draws the model of a projectile. State bit 1 must be off and bit 0x10000 on. */
void Shot_DrawModel(Shot *self, void *layer) {
    if ((self->state & 1) == 0 && self->model != NULL && (self->state & 0x10000) != 0) {
        Model_DrawMtx(self->model, layer, self->drawMtx, &self->modelScale);
    }
}

/* 8009B158 size 0x14 proven: draws effect +10 */
void Shot_DrawEffect(Shot *self) {
    void *temp_r3;

    temp_r3 = self->effect;
    if (temp_r3 != NULL) {
        Effect_AddToDraw((s32) temp_r3);
    }
}

/* 8009B16C size 0x3C proven: releases and sets state bit 1 */
void Shot_Kill(Shot *self) {
    Shot_Release(self);
    self->state = 1;
    self->record = NULL;
}

/* 8009B1A8 size 0xC proven: returns state bit 1; used to find a free slot */
s32 Shot_IsFree(Shot *self) {
    return self->state & 1;
}
