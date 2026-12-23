/* game/menu/title_opening__800EBE84.c: COpening_DrawEffects. Belongs to game/menu/title_opening.c, kept apart because its declarations differ from its neighbours'. */
/* 800EBE84 size 0xA4 proven: draws 100 effects */
#include "wb/menu.h"

typedef struct OpeningCut {
    /* 0x0 */ u8 unk0_[0x12D4];
    /* 0x12D4 */ s32 effectStart[100];
    /* 0x1464 */ s32 effectId[100];  /* -1 none */
    /* 0x15F4 */ u8 unk15F4_[0x32C];
} OpeningCut;

typedef struct Opening {
    /* 0x0 */ s32 state;
    /* 0x4 */ u8 unk4_[0x1C];
    /* 0x20 */ OpeningCut *cuts;
    /* 0x24 */ s32 cut;
    /* 0x28 */ u8 unk28_[0x4];
    /* 0x2C */ s32 frame;
    /* 0x30 */ u8 unk30_[0x1A9C];
    /* 0x1ACC */ void *effects[100];
} Opening;

void Effect_AddToDraw(void *self);

/* Adds the effects of the current cut to the drawing list, each from its start frame on. */
void COpening_DrawEffects(Opening *self) {
    s32 i;

    if (self->state == 4) {
        for (i = 0; i < 100; i++) {
            if (self->cuts[self->cut].effectId[i] >= 0 && self->cuts[self->cut].effectStart[i] <= self->frame) {
                Effect_AddToDraw(self->effects[i]);
            }
        }
    }
}
