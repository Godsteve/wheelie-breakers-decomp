/* game/story/menu_optionview__800AD720.c: OptionTopView_Start. Belongs to game/story/menu_optionview.c, kept apart because its declarations differ from its neighbours'. */
/* 800AD720 size 0x150 tested: binds texts by message id and starts the open anims; class name invented | live: off: texts missing or nothing drawn */
#include "wb/story.h"

extern void *gTextData;
void *TextData_GetText(void *self, s32 file, s32 group, s32 index);
extern void *gMenuData;
void MenuData_SetHelpText(void *self, void *text);
void Anm_SetFrame(void *anm, f32 frame);

#ifndef ANMOBJ_STRUCT
#define ANMOBJ_STRUCT
typedef struct AnmObj {
    u8 unk0[0x20];
    s32 lastFrame; /* 0x20 */
} AnmObj;
#endif
/* tables of the view, in the order of the original file */
static s32 sModelFlags[6] = {2, 0, 2, 0, 2, 0};
static char sAnimNames[6][0x40] = {"m32_01", "m32_01", "m32_02", "m32_02", "m32_04", "m32_04"};
static char sPaneNames[14][0x10] = {
    "F_m01", "F_m01", "F_m01", "F_m01", "F_m01", "Btn3A", "C_btn3A", "Model0", "Model1", "Model2", "Model3", "Model4", "BtnHelp", "BtnHelp",
};
static s32 sTextFile[10] = {18, 18, 18, 18, 18, 18, 18, 18, 18, 18};
static s32 sTextGroup[10] = {0, 0, 0, 0, 1, 0, 0, 0, 0, 0};
static s32 sTextIndex[10] = {0x64D, 0x59C, 0x652, 0x1F15, 0x653, 0x654, 0xC1A, 0x659, 0x1F16, 0x65A};

typedef struct OptionTopView {
    void *models[14];
    AnmObj *anims[54];  /* 0x038: 6 per button */
    s32 buttonState[5]; /* 0x110 */
    s32 cursor;         /* 0x124 */
    s32 ready;          /* 0x128 */
    u8 unk12C[0x140];
    void *texts[10];    /* 0x26C: 5-9 are the help lines */
} OptionTopView;
void OptionTopView_SetButtonState(OptionTopView *self, s32 button, s32 state);

#pragma cplusplus on
extern "C" {
/* Brings the option list to its starting state with the cursor on the first page and shows the help line for
 * it. */
void OptionTopView_Start(OptionTopView *self) {
    void *textData;

    for (s32 i = 0; i < 5; i++) {
        /* All buttons start idle (1). */
        self->buttonState[i] = 1;
        OptionTopView_SetButtonState(self, i, 1);
    }
    /* The first button is selected. */
    self->cursor = 0;
    OptionTopView_SetButtonState(self, 0, 0);
    {
        for (s32 i = 0; i < 30; i++) {
            /* Jump to the last frame, so no change of state is seen when the screen opens. */
            Anm_SetFrame(self->anims[i], self->anims[i]->lastFrame);
        }
    }
    textData = gTextData;
    if (textData != NULL) {

        /* Texts 0 to 4 are the button names, 5 to 9 the help lines. */
        for (s32 i = 0; i < 10; i++) {
            self->texts[i] = TextData_GetText(textData, sTextFile[i], sTextGroup[i], sTextIndex[i]);
        }
    }
    self->ready = 1;
    if (gMenuData != NULL) {
        MenuData_SetHelpText(gMenuData, self->texts[self->cursor + 5]);
    }
}
}
#pragma cplusplus reset
