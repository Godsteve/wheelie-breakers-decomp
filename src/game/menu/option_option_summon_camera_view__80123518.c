/* game/menu/option_option_summon_camera_view__80123518.c: OptionSummonCameraView_Reset. Belongs to game/menu/option_option_summon_camera_view.c, kept apart because its declarations differ from its neighbours'. */
/* 80123518 size 0x1D0 proven: texts ON, OFF, "Summoning Camera" */
#include "wb/menu.h"

#pragma cplusplus on
extern "C" {
typedef struct Anm {
    u8 unk0[0x20];
    s32 length;
} Anm;

typedef struct OptionSummonCameraView {
    void *models[10];
    Vec3f modelPos[5];          /* 0x28 */
    Anm *anims[15];             /* 0x64 */
    s32 itemState[2];           /* 0xA0 */
    s32 cursor;                 /* 0 on, 1 off */
    s32 visible;
    Vec3f textPos[5];           /* 0xB0 */
    Vec3f textSize[5];          /* 0xEC */
    s32 fontSize[5];            /* 0x128 */
    s32 textAlign[5];           /* 0x13C: 0 left, 2 centre */
    const char *texts[5];       /* 0x150: helps start at 3 */
    u8 canClose;                /* 0x164: show the button help */
    f32 widthScale;             /* 0.75 in widescreen */
} OptionSummonCameraView;
extern void *gTextData;
extern void *gMenuData;
const char *TextData_GetText(void *textData, s32 file, s32 group, s32 name);
void MenuData_SetHelpText(void *menuData, const char *text);
void Anm_SetFrame(Anm *anm, f32 frame);
void Anm_Restart(Anm *anm);
void *Anm_GetObj(Anm *anm);
void Model_SetAnim(void *model, void *obj);
extern s32 sOptionSummonCameraTextGroup[5];
extern s32 lbl_802A7DE0[5];
extern s32 sOptionSummonCameraTextId[5];
extern void *gGameData;
u8 *GameData_GetActiveSlot(void *gameData);
void OptionSummonCameraView_SetItemState(OptionSummonCameraView *self, s32 item, s32 state);

/* Puts the "Summoning Camera" option page in its start state. The item that belongs to the setting in the save
 * slot (+0x917) is marked: item 0 is on, item 1 is off. */
void OptionSummonCameraView_Reset(OptionSummonCameraView *self) {
    void *textData;

    textData = gTextData;
    if (textData != NULL) {
        for (s32 text = 0; text < 5; text++) {
            self->texts[text] = TextData_GetText(textData, sOptionSummonCameraTextGroup[text], lbl_802A7DE0[text], sOptionSummonCameraTextId[text]);
        }
    }
    for (s32 i = 0; i < 2; i++) {
        /* state 1: normal */
        self->itemState[i] = 1;
        OptionSummonCameraView_SetItemState(self, i, 1);
    }
    if (GameData_GetActiveSlot(gGameData)[0x917] != 0) {
        self->cursor = 0;
    } else {
        self->cursor = 1;
    }
    /* state 2: chosen */
    OptionSummonCameraView_SetItemState(self, self->cursor, 2);
    for (s32 i = 0; i < 12; i++) {
        /* show the last frame of every animation at once */
        Anm_SetFrame(self->anims[i], (f32)self->anims[i]->length);
    }
    /* the same choice is made once more now that the page is visible */
    self->visible = 1;
    self->canClose = 0;
    if (GameData_GetActiveSlot(gGameData)[0x917] != 0) {
        self->cursor = 0;
        OptionSummonCameraView_SetItemState(self, 0, 2);
        if (self->itemState[1] != 1) {
            OptionSummonCameraView_SetItemState(self, 1, 1);
        }
    } else {
        self->cursor = 1;
        OptionSummonCameraView_SetItemState(self, 1, 2);
        if (self->itemState[0] != 1) {
            OptionSummonCameraView_SetItemState(self, 0, 1);
        }
    }
}
}
#pragma cplusplus reset
