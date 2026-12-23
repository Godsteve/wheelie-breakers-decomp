/* game/menu/matchup_match_up_top_task_part7.c  0x8011C89C-0x8011C970. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CMatchUpTopView_OnKey(void *arg0, s32 arg1);
M2C_UNK CMatchUpTopView_SetItemState(void *, s32, M2C_UNK);
M2C_UNK MenuData_SetHelpText(s32, s32);
extern s32 gMenuData;

/* 8011C89C size 0xD4 proven: up/down over 1..4 */
s32 CMatchUpTopView_OnKey(void *arg0, s32 arg1) {
    s32 temp_r31;
    s32 temp_r4;

    temp_r31 = M2C_FIELD(arg0, s32 *, 0x124);
    switch (arg1) {                                 /* irregular */
    case 8:
        M2C_FIELD(arg0, s32 *, 0x124) = (s32) (temp_r31 - 1);
        break;
    case 4:
        M2C_FIELD(arg0, s32 *, 0x124) = (s32) (temp_r31 + 1);
        break;
    }
    temp_r4 = M2C_FIELD(arg0, s32 *, 0x124);
    if (temp_r4 > 4) {
        M2C_FIELD(arg0, s32 *, 0x124) = 1;
    } else if (temp_r4 < 1) {
        M2C_FIELD(arg0, s32 *, 0x124) = (s32) (temp_r4 + 4);
    }
    MenuData_SetHelpText(gMenuData, M2C_FIELD((arg0 + ((M2C_FIELD(arg0, s32 *, 0x124) + 6) * 4)), s32 *, 0x2AC));
    if (temp_r31 != (s32) M2C_FIELD(arg0, s32 *, 0x124)) {
        CMatchUpTopView_SetItemState(arg0, temp_r31, 1);
        CMatchUpTopView_SetItemState(arg0, M2C_FIELD(arg0, s32 *, 0x124), 0);
    }
    return M2C_FIELD(arg0, s32 *, 0x124);
}
