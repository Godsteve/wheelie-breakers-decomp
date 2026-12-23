/* game/story/menu_profiledataview__800A7FA8.c: ProfileDataView_Start. Belongs to game/story/menu_profiledataview.c, kept apart because its declarations differ from its neighbours'. */
/* 800A7FA8 size 0x240 tested: binds texts by message id and starts the open anims; class name invented | live: Start off: no list, Load had run */
#include "wb/story.h"

extern void *gTextData;
extern void *gGameData;
extern void *gMenuData;
void *TextData_GetText(void *self, s32 file, s32 group, s32 index);
void MenuData_SetHelpText(void *self, void *text);
void *GameData_GetActiveSlot(void *self);

typedef struct AnmObj {
    u8 unk0[0x20];
    s32 lastFrame; /* 0x20 */
} AnmObj;

void Anm_SetFrame(void *anm, f32 frame);
void Anm_Stop(void *anm);
void Anm_Restart(void *anm);
void *Anm_GetObj(void *anm);
void Model_SetAnim(void *model, void *anmObj);
s32 GameData_IsSlotUsed(void *self, s32 slot);

typedef struct ProfileDataView {
    void *models[14];
    AnmObj *anims[54];     /* 0x038: 6 per button */
    s32 buttonState[5];    /* 0x110 */
    s32 cursor;            /* 0x124 */
    s32 unk128;            /* 0x128 */
    s32 ready;             /* 0x12C */
    s32 unk130;            /* 0x130 */
    u8 unk134[0x180];
    void *texts[4];        /* 0x2B4 */
    void *textsA[2];       /* 0x2C4 */
    void *textsB[2];       /* 0x2CC */
    void *helpTexts[2];    /* 0x2D4: empty slot, used slot */
} ProfileDataView;

extern s32 lbl_8026A538[4];
extern s32 lbl_802A69B0[4];
extern s32 lbl_8026A548[4];
extern s32 lbl_803B1318[2];
extern s32 lbl_803B1F78[2];
extern s32 lbl_803B1320[2];
extern s32 lbl_803B1328[2];
extern s32 lbl_803B1F80[2];
extern s32 lbl_803B1330[2];
extern s32 lbl_803B1338[2];
extern s32 lbl_803B1F88[2];
extern s32 lbl_803B1340[2];
#pragma cplusplus on
extern "C" {
void ProfileDataView_SetButtonState(ProfileDataView *self, s32 button, s32 state);

/* Puts the profile list page into its start state: first save slot selected, all animations at their end, and
 * the texts are fetched. */
void ProfileDataView_Start(ProfileDataView *self) {
    for (s32 i = 0; i < 5; i++) {
        self->buttonState[i] = 1;
        ProfileDataView_SetButtonState(self, i, 1);
    }
    self->cursor = 0;
    ProfileDataView_SetButtonState(self, 0, 0);
    for (s32 i = 0; i < 30; i++) {
        /* At the last frame, so nothing moves at the start. */
        Anm_SetFrame(self->anims[i], self->anims[i]->lastFrame);
    }
    void *textData = gTextData;
    if (textData != NULL) {
        for (s32 i = 0; i < 4; i++) {
            /* Several groups of texts; three tables each give group, sub group and number. */
            self->texts[i] = TextData_GetText(textData, lbl_8026A538[i], lbl_802A69B0[i], lbl_8026A548[i]);
        }
    }
    if (textData != NULL) {
        for (s32 i = 0; i < 2; i++) {
            self->textsA[i] = TextData_GetText(textData, lbl_803B1318[i], lbl_803B1F78[i], lbl_803B1320[i]);
        }
        for (s32 i = 0; i < 2; i++) {
            self->textsB[i] = TextData_GetText(textData, lbl_803B1328[i], lbl_803B1F80[i], lbl_803B1330[i]);
        }
        for (s32 i = 0; i < 2; i++) {
            self->helpTexts[i] = TextData_GetText(textData, lbl_803B1338[i], lbl_803B1F88[i], lbl_803B1340[i]);
        }
    }
    self->ready = 1;
    self->unk130 = 0;
    self->unk128 = 1;
    /* One help line for empty slots (0) and one for used slots (1). */
    s32 used = GameData_IsSlotUsed(gGameData, self->cursor);
    MenuData_SetHelpText(gMenuData, self->helpTexts[used]);
}
}
#pragma cplusplus reset
