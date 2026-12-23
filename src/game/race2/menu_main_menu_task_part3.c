/* game/race2/menu_main_menu_task_part3.c  0x8008B4B4-0x8008B59C. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

s32 MainMenuDisp_MoveCursor(void *arg0, s32 arg1);
M2C_UNK MainMenuDisp_SetButtonState(void *, s32, M2C_UNK);
M2C_UNK MenuData_SetHelpText(s32, s32);
extern s32 gMenuData;

/* 8008B4B4 size 0xE8 proven: changes state of old and new button */
s32 MainMenuDisp_MoveCursor(void *arg0, s32 arg1) {
    s32 temp_r5;
    s32 temp_r6;

    temp_r6 = M2C_FIELD(arg0, s32 *, 0x1CC);
    switch (arg1) {                                 /* irregular */
    case 8:
        M2C_FIELD(arg0, s32 *, 0x1CC) = (s32) (temp_r6 - 1);
        break;
    case 4:
        M2C_FIELD(arg0, s32 *, 0x1CC) = (s32) (temp_r6 + 1);
        break;
    }
    temp_r5 = M2C_FIELD(arg0, s32 *, 0x1CC);
    if (temp_r5 > 4) {
        M2C_FIELD(arg0, s32 *, 0x1CC) = (s32) (M2C_FIELD(arg0, s32 *, 0x1CC) % 5);
    } else if (temp_r5 < 0) {
        M2C_FIELD(arg0, s32 *, 0x1CC) = (s32) (temp_r5 + 5);
    }
    if (temp_r6 != (s32) M2C_FIELD(arg0, s32 *, 0x1CC)) {
        MainMenuDisp_SetButtonState(arg0, temp_r6, 1);
        MainMenuDisp_SetButtonState(arg0, M2C_FIELD(arg0, s32 *, 0x1CC), 0);
    }
    MenuData_SetHelpText(gMenuData, M2C_FIELD((arg0 + ((M2C_FIELD(arg0, s32 *, 0x1CC) + 5) * 4)), s32 *, 0x294));
    return M2C_FIELD(arg0, s32 *, 0x1CC);
}
