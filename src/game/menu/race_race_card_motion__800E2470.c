/* game/menu/race_race_card_motion__800E2470.c: CRaceCardMotion_DrawModel. Belongs to game/menu/race_race_card_motion.c, kept apart because its declarations differ from its neighbours'. */
/* 800E2470 size 0x70 proven: Model_Draw of +10 between start and end frame */
#include "wb/menu.h"

typedef struct CardMotionParam {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 endFrame;
    /* 0x04 */ u8 unk4[0xEC];
    /* 0xF0 */ s16 modelStartFrame;
} CardMotionParam;

typedef struct CardMotion {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ CardMotionParam *param;
    /* 0x08 */ s32 unk8[2];
    /* 0x10 */ void *model;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ f32 mtx[3][4];
    /* 0x48 */ s32 frame;
    /* 0x4C */ u8 unk4C[0x2C];
    /* 0x78 */ u8 drawn;
} CardMotion;

void Model_DrawMtx(void *model, void *layer, f32 (*mtx)[4], void *color);

/* Draws the model of the effect of a used card between its start frame and the end of the effect, and notes
 * that it was drawn. */
void CRaceCardMotion_DrawModel(CardMotion *self, void *layer) {
    if (self->param != NULL && self->frame <= self->param->endFrame && self->model != NULL
        && self->frame >= self->param->modelStartFrame) {
        Model_DrawMtx(self->model, layer, self->mtx, NULL);
        self->drawn = 1;
    }
}
