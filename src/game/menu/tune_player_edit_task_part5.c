/* game/menu/tune_player_edit_task_part5.c  0x80115558-0x80115594. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CPlayerEditMenu_Draw(void *arg0);
s32 CPlayerEditTask_Draw(void *arg0);

/* 80115558 size 0x3C proven: vtable slot +68 of RTTI class CPlayerEditTask */
s32 CPlayerEditTask_Draw(void *arg0) {
    s32 temp_r0;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x18);
    if ((temp_r0 != 0) && (temp_r0 == 1)) {
        CPlayerEditMenu_Draw(M2C_FIELD(arg0, void **, 0x1C));
    }
    return 0;
}
