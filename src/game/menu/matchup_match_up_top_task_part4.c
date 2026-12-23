/* game/menu/matchup_match_up_top_task_part4.c  0x8011BF48-0x8011BF84. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CMatchUpTopMenu_Draw(void *arg0);
s32 CMatchUpTopTask_Draw(void *arg0);

/* 8011BF48 size 0x3C proven: vtable slot +68 of RTTI class CMatchUpTopTask */
s32 CMatchUpTopTask_Draw(void *arg0) {
    s32 temp_r0;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x18);
    if ((temp_r0 != 0) && (temp_r0 == 1)) {
        CMatchUpTopMenu_Draw(M2C_FIELD(arg0, void **, 0x1C));
    }
    return 0;
}
