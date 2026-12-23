/* game/story/menu_optionview__800AE3F0.c: OptionSoundView_Start. Belongs to game/story/menu_optionview.c, kept apart because its declarations differ from its neighbours'. */
/* 800AE3F0 size 0x1A4 tested: binds texts by message id and starts the open anims; class name invented | live: off: texts missing or nothing drawn */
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

typedef struct SaveSlotSound {
    u8 unk0[0x910];
    s16 volumes[3]; /* 0x910 */
} SaveSlotSound;

typedef struct OptionSoundView {
    void *models[30];
    AnmObj *anims[33];    /* 0x078 */
    AnmObj *volumeAnm[6]; /* 0x0FC */
    s32 buttonState[3];   /* 0x114 */
    s32 volumes[3];       /* 0x120 */
    s32 cursor;           /* 0x12C */
    s32 ready;            /* 0x130 */
    u8 unk134[0xE0];
    void *texts[7];       /* 0x214 */
    u8 unk230;
    u8 unk231[0x7];
    u8 unk238;
    u8 unk239;
} OptionSoundView;

extern s32 lbl_8026B2A0[];
#pragma cplusplus on
extern "C" {
void OptionSoundView_SetButtonState(OptionSoundView *self, s32 button, s32 state);

/* Brings the sound page to its starting state: loads the texts, reads the three volumes of the active save slot
 * and sets the bars to them. */
void OptionSoundView_Start(OptionSoundView *self) {
    /* All constant tables of this file lie in one block; the three used here give file, group and index of each text. */
    s32 *tables = lbl_8026B2A0;
    void *textData = gTextData;
    if (textData != NULL) {
        s32 *textIndex = &tables[0x330 / 4];
        s32 *textGroup = &tables[0x314 / 4];
        s32 *textFile = &tables[0x2F8 / 4];

        for (s32 i = 0; i < 7; i++) {
            self->texts[i] = TextData_GetText(textData, textFile[i], textGroup[i], textIndex[i]);
        }
    }
    for (s32 i = 0; i < 3; i++) {
        self->buttonState[i] = 1;
        OptionSoundView_SetButtonState(self, i, 1);
    }
    self->cursor = 0;
    /* The first row is shown as pressed because the page does not have the focus yet. */
    OptionSoundView_SetButtonState(self, 0, 2);
    SaveSlotSound *slot = (SaveSlotSound *)GameData_GetActiveSlot(gGameData);
    /* Volumes of effects, music and voice, 1 to 10. */
    self->volumes[0] = slot->volumes[0];
    self->volumes[1] = slot->volumes[1];
    self->volumes[2] = slot->volumes[2];
    for (s32 i = 0; i < 18; i++) {
        /* Jump to the last frame, so no change of state is seen when the screen opens. */
        Anm_SetFrame(self->anims[i], self->anims[i]->lastFrame);
    }
    for (s32 i = 0; i < 3; i++) {
        /* The frame of the bar animation is the volume. */
        Anm_SetFrame(self->volumeAnm[i], self->volumes[i]);
        Anm_Stop(self->volumeAnm[i]);
    }
    self->ready = 1;
    self->unk230 = 0;
    self->unk238 = 0;
    self->unk239 = 0;
}
}
#pragma cplusplus reset
