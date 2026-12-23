/* game/race2/menu_strap_menu_task__80096E38.c: StrapMenu_UpdateStrap. Belongs to game/race2/menu_strap_menu_task.c, kept apart because its declarations differ from its neighbours'. */
/* 80096E38 size 0x36C proven: fade in, wait, fade out */
#include "wb/race2.h"

extern void *g_graphics;
extern void *g_padManager;

typedef struct StrapPicture {
    void *model; /* 0x0 */
} StrapPicture;

typedef struct StrapMenuFade {
    u8 unk0[0x4];
    StrapPicture *back; /* 0x4 */
    StrapPicture *picture; /* 0x8 */
    u8 unkC[0x4];
    s32 step; /* 0x10: 0 fade in, 1 show, 2 fade out */
    u8 unk14[0x4];
    s32 pictureIndex; /* 0x18: the two pictures alternate */
    s32 showCount; /* 0x1C */
    u8 unk20[0x10];
    u8 alpha; /* 0x30 */
    s32 frame; /* 0x34 */
    u8 canSkip; /* 0x38: set after one second */
} StrapMenuFade;

#pragma cplusplus on
extern "C" {
s32 Pad_IsTrig(void *self, s32 channel, u32 buttons);
void Model_SetAlpha(void *model, u8 alpha);
void CLwGraphics_SetClearColor(void *self, u8 r, u8 g, u8 b);

/* Returns 0 after the fade out. */
s32 StrapMenu_UpdateStrap(StrapMenuFade *self) {
    void *pad = g_padManager;
    s32 isRunning = 1;

    switch (self->step) {
    case 0:
        self->frame++;
        if (self->frame > 30) {
            self->alpha = 255;
            self->step = 1;
            self->frame = 0;
        } else {
            self->alpha = 255.0f * (self->frame / 30.0f);
        }
        Model_SetAlpha(self->back->model, self->alpha);
        Model_SetAlpha(self->picture->model, self->alpha);
        break;
    case 1:
        self->frame++;
        for (s32 i = 0; i < 4; i++) {
            if (Pad_IsTrig(pad, i, 8) || Pad_IsTrig(pad, i, 4) || Pad_IsTrig(pad, i, 1) || Pad_IsTrig(pad, i, 2) || Pad_IsTrig(pad, i, 0x800) ||
                Pad_IsTrig(pad, i, 0x400) || Pad_IsTrig(pad, i, 0x2000) || Pad_IsTrig(pad, i, 0x4000) || Pad_IsTrig(pad, i, 0x10) ||
                Pad_IsTrig(pad, i, 0x200) || Pad_IsTrig(pad, i, 0x100)) {
                if (self->canSkip) {
                    self->step = 2;
                    self->frame = 0;
                }
            }
        }
        if (!self->canSkip && self->frame >= 60) {
            self->canSkip = 1;
        }
        if (self->frame > 300) {
            self->showCount++;
            if (self->showCount >= 4) {
                self->step = 2;
            } else {
                self->pictureIndex = (self->pictureIndex + 1) % 2;
            }
            self->frame = 0;
        }
        break;
    case 2:
        CLwGraphics_SetClearColor(g_graphics, 255, 255, 255);
        self->frame++;
        if (self->frame > 30) {
            self->alpha = 0;
            isRunning = 0;
        } else {
            self->alpha = 255.0f * (1.0f - self->frame / 30.0f);
        }
        Model_SetAlpha(self->back->model, self->alpha);
        Model_SetAlpha(self->picture->model, self->alpha);
        break;
    }
    for (s32 i = 0; i < 4; i++) {
        if (Pad_IsTrig(pad, i, 0x800)) {
            break;
        }
    }
    return isRunning;
}
}
#pragma cplusplus reset
