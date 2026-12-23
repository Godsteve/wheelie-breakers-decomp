/* game/story/menu_optionview_part5.c  0x800AEB94-0x800AEBFC. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

M2C_UNK MenuData_SetHelpText(s32, s32, void *);
void OptionSoundView_SetButtonState(void *self, s32 button, s32 state);
void OptionSoundView_SetCursorState(void *self, s32 state);
void OptionSoundView_SetGuideVisible(void *arg0, s8 arg1);
void OptionSoundView_ShowHelp(void *arg0);
extern s32 gMenuData;

/* 800AEB94 size 0x40 likely: tail call to SetButtonState for the current cursor | live: ran only where expected */
/* Shows the row under the cursor (+12C) as selected (0), idle (1) or pressed (2). Other values do nothing. */
void OptionSoundView_SetCursorState(void *self, s32 state) {
    if (state == 0) {
        OptionSoundView_SetButtonState(self, M2C_FIELD(self, s32 *, 0x12C), 0);
    } else if (state == 1) {
        OptionSoundView_SetButtonState(self, M2C_FIELD(self, s32 *, 0x12C), 1);
    } else if (state == 2) {
        OptionSoundView_SetButtonState(self, M2C_FIELD(self, s32 *, 0x12C), 2);
    }
}

/* 800AEBD4 size 0x8 tested: live test: Repeated live: with it off only the button guide is missing, and the volume can still be changed. OptionSoundView_Draw uses the byte only for the guide models. | was OptionSoundView_SetActi */
void OptionSoundView_SetGuideVisible(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0x230) = arg1;
}

/* 800AEBDC size 0x20 tested: sets base help text for the cursor | live: off/on on the options screen */
void OptionSoundView_ShowHelp(void *arg0) {
    MenuData_SetHelpText(gMenuData, M2C_FIELD((arg0 + ((M2C_FIELD(arg0, s32 *, 0x12C) + 4) * 4)), s32 *, 0x214), arg0);
}
