/* game/race2/menu_title_task_part4.c  0x8008A024-0x8008A210. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

void CPadErrTask_Create(void *task);
void CPadErrTask_SetWatch(void *self, s32 pad, s32 watch);
void *File_dtor(void *arg0, s32 arg1);
s32 Pad_IsTrig(void *self, s32 pad, u32 buttons);
s32 SceneManager_GetLayer(s32 *arg0, s32 arg1);
void TitleDisp_Draw(s32 *arg0, s32 arg1);
TitleFiles *TitleFiles_ctor(TitleFiles *self);
void *TitleFiles_dtor(TitleFiles *self, s32 arg1);
s32 Title_CheckStart(void *self);
void Title_Draw(void *arg0);
s32 Title_Update(void *self);
void __dl__FPv(s32 arg0);
extern GameData *gGameData;
extern void *gPadErrTask;
extern void *g_padManager;
extern s32 *g_sceneManager;

/* 8008A024 size 0x48 proven: updates and tests start */
/* Runs the title screen for one frame. Returns 0 when the player has started the game, otherwise 1. */
s32 Title_Update(void *self) {
    s32 result = 1;

    switch (M2C_FIELD(self, s32 *, 8)) {
    case 2:
        break;
    case 1:
        result = Title_CheckStart(self);
        break;
    }
    return result;
}

/* 8008A06C size 0x40 proven: forwards to TitleDisp_Draw */
void Title_Draw(void *arg0) {
    TitleDisp_Draw(M2C_FIELD(arg0, s32 **, 4), SceneManager_GetLayer(g_sceneManager, 0x12));
}

/* 8008A0AC size 0xB0 proven: pad test for start */
/* the first pad that presses the button becomes the main pad; 0 ends the title */
s32 Title_CheckStart(void *self) {
    s32 result = 1;
    void *padManager;
    s32 pressed = 0;
    s32 pad;

    padManager = g_padManager;
    for (pad = 0; pad < 4; pad++) {
        if (Pad_IsTrig(padManager, pad, 0x800) != 0) {
            pressed = 1;
            gGameData->mainPad = pad;
            if (gPadErrTask == NULL) {
                CPadErrTask_Create(gPadErrTask);
            }
            CPadErrTask_SetWatch(gPadErrTask, pad, 1);
            break;
        }
    }
    if (pressed != 0) {
        result = 0;
    }
    return result;
}

/* 8008A15C size 0x10 proven: clears members */
TitleFiles *TitleFiles_ctor(TitleFiles *self) {
    self->bgFile = NULL;
    self->state = 0;
    return self;
}

/* 8008A16C size 0xA4 proven: closes files */
void *TitleFiles_dtor(TitleFiles *self, s32 arg1) {
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;

    if (self != NULL) {
        temp_r3 = self->bgFile;
        if (temp_r3 != NULL) {
            File_dtor(temp_r3, 1);
            self->bgFile = NULL;
        }
        temp_r3_2 = self->posFile;
        if (temp_r3_2 != NULL) {
            File_dtor(temp_r3_2, 1);
            self->posFile = NULL;
        }
        temp_r3_3 = self->iconFile;
        if (temp_r3_3 != NULL) {
            File_dtor(temp_r3_3, 1);
            self->iconFile = NULL;
        }
        if (arg1 > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}
