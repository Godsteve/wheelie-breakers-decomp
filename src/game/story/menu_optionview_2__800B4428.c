/* game/story/menu_optionview_2__800B4428.c: OptionDataView_Start. Belongs to game/story/menu_optionview_2.c, kept apart because its declarations differ from its neighbours'. */
/* 800B4428 size 0x13C tested: binds texts by message id and starts the open anims; texts Data Management, Save, Load, Auto Save; loaded but never drawn; class name invented | live: off: texts missing or nothing drawn */
#include "wb/story.h"

typedef struct SaveSlotFlag {
    u8 unk0[0x870];
    u8 unk870; /* 0x870 */
} SaveSlotFlag;

extern void *gTextData;
void *TextData_GetText(void *self, s32 file, s32 group, s32 index);
void Anm_SetFrame(void *anm, f32 frame);

#ifndef ANMOBJ_STRUCT
#define ANMOBJ_STRUCT
typedef struct AnmObj {
    u8 unk0[0x20];
    s32 lastFrame; /* 0x20 */
} AnmObj;
#endif
extern void *gGameData;
extern s32 lbl_8026BA40[];
SaveSlotFlag *GameData_GetActiveSlot(void *self);

typedef struct OptionDataView {
    void *models[40];
    AnmObj *anims[13];  /* 0x0A0 */
    s32 buttonState[6]; /* 0x0D4 */
    s32 unkEC;          /* 0x0EC */
    s32 deleteState;    /* 0x0F0 */
    s32 ready;          /* 0x0F4 */
    s32 cursor;         /* 0x0F8 */
    u8 unkFC[0x1EC];
    void *texts[15];    /* 0x2E8 */
    u8 unk324;
    u8 unk325;
    u8 unk326[0x86];
    u8 unk3AC;
} OptionDataView;

#pragma cplusplus on
extern "C" {
/* Brings the data page to its starting state: loads the texts and sets the five buttons idle. A byte of the
 * active save slot (+870) sets the field +F0 to 0 or 1; no use of that field was found. */
void OptionDataView_Start(OptionDataView *self) {
    /* All constant tables of this file lie in one block; the three used here give file, group and index of each text. */
    s32 *tables = lbl_8026BA40;
    void *textData;

    self->unk324 = 0;
    self->unk325 = 0;
    textData = gTextData;
    if (textData != NULL) {
        s32 *textIndex = &tables[0x1F8 / 4];
        s32 *textGroup = &tables[0x1BC / 4];
        s32 *textFile = &tables[0x180 / 4];

        for (s32 n = 0; n < 15; n++) {
            self->texts[n] = TextData_GetText(textData, textFile[n], textGroup[n], textIndex[n]);
        }
    }
    self->buttonState[0] = 1;
    self->buttonState[1] = 1;
    self->buttonState[2] = 1;
    self->buttonState[3] = 1;
    self->buttonState[4] = 1;
    self->buttonState[5] = 0;
    for (s32 i = 0; i < 10; i++) {
        /* Jump to the last frame, so no change of state is seen when the screen opens. */
        Anm_SetFrame(self->anims[i], self->anims[i]->lastFrame);
    }
    self->ready = 1;
    self->cursor = 0;
    self->unk3AC = 0;
    /* The meaning of this byte is not known; it only chooses between 0 and 1 here. */
    if (GameData_GetActiveSlot(gGameData)->unk870 != 0) {
        self->deleteState = 0;
    } else {
        self->deleteState = 1;
    }
}
}
#pragma cplusplus reset
