/* game/story/menu_tuneupview_part3.c  0x800B7BD8-0x800B7CC4. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

M2C_UNK MenuData_SetHelpText(s32, s32);
s32 TuneUpView_MoveCursor(void *arg0, s32 arg1);
M2C_UNK TuneUpView_SetButtonState(void *, s32, M2C_UNK);
extern s32 gMenuData;

/* 800B7BD8 size 0xEC tested: changes cursor field, refreshes help text; class name invented | live: off: cursor does not move */
s32 TuneUpView_MoveCursor(void *arg0, s32 arg1) {
    s32 temp_r31;
    s32 temp_r5;

    temp_r31 = M2C_FIELD(arg0, s32 *, 0x140);
    switch (arg1) {                                 /* irregular */
    case 8:
        M2C_FIELD(arg0, s32 *, 0x140) = (s32) (temp_r31 - 1);
        break;
    case 4:
        M2C_FIELD(arg0, s32 *, 0x140) = (s32) (temp_r31 + 1);
        break;
    }
    temp_r5 = M2C_FIELD(arg0, s32 *, 0x140);
    if (temp_r5 > 5) {
        M2C_FIELD(arg0, s32 *, 0x140) = (s32) (M2C_FIELD(arg0, s32 *, 0x140) % 6);
    } else if (temp_r5 < 0) {
        M2C_FIELD(arg0, s32 *, 0x140) = (s32) (temp_r5 + 6);
    }
    MenuData_SetHelpText(gMenuData, M2C_FIELD((arg0 + ((M2C_FIELD(arg0, s32 *, 0x140) + 6) * 4)), s32 *, 0x2C8));
    if (temp_r31 != (s32) M2C_FIELD(arg0, s32 *, 0x140)) {
        TuneUpView_SetButtonState(arg0, temp_r31, 1);
        TuneUpView_SetButtonState(arg0, M2C_FIELD(arg0, s32 *, 0x140), 0);
    }
    return M2C_FIELD(arg0, s32 *, 0x140);
}
