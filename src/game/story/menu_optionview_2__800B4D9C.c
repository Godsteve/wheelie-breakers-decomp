/* game/story/menu_optionview_2__800B4D9C.c: OptionEditView_Start. Belongs to game/story/menu_optionview_2.c, kept apart because its declarations differ from its neighbours'. */
/* 800B4D9C size 0x130 tested: binds texts by message id and starts the open anims; class name invented | live: off: texts missing or nothing drawn */
#include "wb/story.h"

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
extern s32 lbl_8026BF88[9];
extern s32 lbl_802A6A08[9];
extern s32 lbl_8026BFAC[9];

typedef struct OptionEditView {
    void *models[35];
    AnmObj *anims[27];  /* 0x08C: 6 per button */
    s32 buttonState[4]; /* 0x0F8 */
    s32 cursor;         /* 0x108 */
    s32 ready;          /* 0x10C */
    u8 unk110[0x120];
    void *texts[9];     /* 0x230 */
} OptionEditView;
void OptionEditView_SetButtonState(OptionEditView *self, s32 button, s32 state);

#pragma cplusplus on
extern "C" {
/* Brings the profile edit page to its starting state: loads the texts, puts the cursor on the first button and
 * ends all animations. */
void OptionEditView_Start(OptionEditView *self) {
    void *textData;
    textData = gTextData;

    if (textData != NULL) {
        for (s32 i = 0; i < 9; i++) {
            /* Look up the texts: file, group and index come from three tables. */
            self->texts[i] = TextData_GetText(textData, lbl_8026BF88[i], lbl_802A6A08[i], lbl_8026BFAC[i]);
        }
    }
    for (s32 i = 0; i < 4; i++) {
        /* All buttons start idle (1). */
        self->buttonState[i] = 1;
        OptionEditView_SetButtonState(self, i, 1);
    }
    self->cursor = 0;
    /* The first row is shown as pressed because the page does not have the focus yet. */
    OptionEditView_SetButtonState(self, 0, 2);
    for (s32 i = 0; i < 24; i++) {
        /* Jump to the last frame, so no change of state is seen when the screen opens. */
        Anm_SetFrame(self->anims[i], self->anims[i]->lastFrame);
    }
    self->ready = 1;
}
}
#pragma cplusplus reset
