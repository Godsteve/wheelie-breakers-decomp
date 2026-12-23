/* game/story/menu_tuneupview__800B7878.c: TuneUpView_Start. Belongs to game/story/menu_tuneupview.c, kept apart because its declarations differ from its neighbours'. */
/* 800B7878 size 0x14C tested: binds texts by message id and starts the open anims; class name invented | live: off: texts missing or nothing drawn */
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
extern void *gGameData;
extern s32 lbl_8026C528[12];
extern s32 lbl_802A6A40[12];
extern s32 lbl_8026C558[12];
void TuneUpView_SetButtonState(TuneUpView *self, s32 button, s32 state);

/* Brings the tune-up menu to its starting state, with the cursor where it was last time. */
void TuneUpView_Start(TuneUpView *self) {
    void *textData;
    s32 i;

    for (i = 0; i < 6; i++) {
        /* All buttons start idle (1). */
        self->buttonState[i] = 1;
        TuneUpView_SetButtonState(self, i, 1);
    }
    /* The last cursor is kept in the game data. */
    self->cursor = M2C_FIELD(gGameData, s32 *, 0x3540);
    TuneUpView_SetButtonState(self, self->cursor, 0);
    {
        s32 i;

        for (i = 0; i < 36; i++) {
            Anm_SetFrame(self->anims[i], ((AnmObj *)self->anims[i])->lastFrame);
        }
    }
    textData = gTextData;
    if (textData != NULL) {
        s32 i;

        /* Texts 0 to 5 are the button names, 6 to 11 the help lines. */
        for (i = 0; i < 12; i++) {
            self->texts[i] = TextData_GetText(textData, lbl_8026C528[i], lbl_802A6A40[i], lbl_8026C558[i]);
        }
    }
    MenuData_SetHelpText(gMenuData, self->texts[self->cursor + 6]);
    self->ready = 1;
}
