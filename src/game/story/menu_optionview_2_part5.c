/* game/story/menu_optionview_2_part5.c  0x800B53EC-0x800B5454. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

M2C_UNK MenuData_SetHelpText(s32, s32, void *);
void OptionEditView_SetButtonState(void *self, s32 button, s32 state);
void OptionEditView_SetCursorState(void *self, s32 state);
void OptionEditView_SetGuideVisible(void *arg0, s8 arg1);
void OptionEditView_ShowHelp(void *arg0);
extern s32 gMenuData;

/* 800B53EC size 0x40 likely: tail call to SetButtonState for the current cursor | live: ran only where expected */
/* Shows the row under the cursor (+108) as selected (0), idle (1) or pressed (2). Other values do nothing. */
void OptionEditView_SetCursorState(void *self, s32 state) {
    if (state == 0) {
        OptionEditView_SetButtonState(self, M2C_FIELD(self, s32 *, 0x108), 0);
    } else if (state == 1) {
        OptionEditView_SetButtonState(self, M2C_FIELD(self, s32 *, 0x108), 1);
    } else if (state == 2) {
        OptionEditView_SetButtonState(self, M2C_FIELD(self, s32 *, 0x108), 2);
    }
}

/* 800B542C size 0x8 tested: live test: Confirmed live by writing the byte: 0 hides the guide, 1 shows it, and the cursor still moves with 0. The proposer's off test is not reliable: +254 is not initialised before the first call  */
void OptionEditView_SetGuideVisible(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0x254) = arg1;
}

/* 800B5434 size 0x20 tested: sets base help text for the cursor | live: off/on on the options screen */
void OptionEditView_ShowHelp(void *arg0) {
    MenuData_SetHelpText(gMenuData, M2C_FIELD((arg0 + ((M2C_FIELD(arg0, s32 *, 0x108) + 5) * 4)), s32 *, 0x230), arg0);
}
