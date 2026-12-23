/* game/story/menu_optionview_2__800B36FC.c: OptionDestinyDrawView_Start. Belongs to game/story/menu_optionview_2.c, kept apart because its declarations differ from its neighbours'. */
/* 800B36FC size 0x1CC tested: binds texts by message id and starts the open anims; texts Destiny Draw ON/OFF; class name invented | live: off: texts missing or nothing drawn */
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

typedef struct SaveSlotDestiny {
    u8 unk0[0x916];
    u8 destinyDraw; /* 0x916 */
} SaveSlotDestiny;

typedef struct OptionDestinyDrawView {
    void *models[25];
    AnmObj *anims[15];  /* 0x064 */
    s32 buttonState[2]; /* 0x0A0: on, off */
    s32 cursor;         /* 0x0A8 */
    s32 ready;          /* 0x0AC */
    u8 unkB0[0xA0];
    void *texts[5];     /* 0x150 */
    u8 unk164;
} OptionDestinyDrawView;

extern s32 lbl_8026B730[];
#pragma cplusplus on
extern "C" {
void OptionDestinyDrawView_SetButtonState(OptionDestinyDrawView *self, s32 button, s32 state);

/* Brings the Destiny Draw page to its starting state. The cursor is put on the first button when the setting of
 * the active save slot is on, else on the second one. */
void OptionDestinyDrawView_Start(OptionDestinyDrawView *self) {
    /* All constant tables of this file lie in one block; the three used here give file, group and index of each text. */
    s32 *tables = lbl_8026B730;
    void *textData = gTextData;
    if (textData != NULL) {
        s32 *textIndex = &tables[0x260 / 4];
        s32 *textGroup = &tables[0x24C / 4];
        s32 *textFile = &tables[0x238 / 4];

        for (s32 i = 0; i < 5; i++) {
            self->texts[i] = TextData_GetText(textData, textFile[i], textGroup[i], textIndex[i]);
        }
    }
    for (s32 i = 0; i < 2; i++) {
        /* All buttons start idle (1). */
        self->buttonState[i] = 1;
        OptionDestinyDrawView_SetButtonState(self, i, 1);
    }
    /* Cursor 0 is on, 1 is off. */
    if (((SaveSlotDestiny *)GameData_GetActiveSlot(gGameData))->destinyDraw) {
        self->cursor = 0;
    } else {
        self->cursor = 1;
    }
    OptionDestinyDrawView_SetButtonState(self, self->cursor, 2);
    for (s32 i = 0; i < 12; i++) {
        /* Jump to the last frame, so no change of state is seen when the screen opens. */
        Anm_SetFrame(self->anims[i], self->anims[i]->lastFrame);
    }
    /* Then the same choice is made once more, and the other button is set to idle. */
    self->ready = 1;
    self->unk164 = 0;
    if (((SaveSlotDestiny *)GameData_GetActiveSlot(gGameData))->destinyDraw) {
        self->cursor = 0;
        OptionDestinyDrawView_SetButtonState(self, 0, 2);
        if (self->buttonState[1] != 1) {
            OptionDestinyDrawView_SetButtonState(self, 1, 1);
        }
    } else {
        self->cursor = 1;
        OptionDestinyDrawView_SetButtonState(self, 1, 2);
        if (self->buttonState[0] != 1) {
            OptionDestinyDrawView_SetButtonState(self, 0, 1);
        }
    }
}
}
#pragma cplusplus reset
