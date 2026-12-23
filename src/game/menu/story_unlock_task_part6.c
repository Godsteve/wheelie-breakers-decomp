/* game/menu/story_unlock_task_part6.c  0x801199CC-0x80119A08. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CUnLockMenu_Draw(void *arg0);
s32 CUnLockTask_Draw(void *arg0);

/* 801199CC size 0x3C proven: vtable slot +68 of RTTI class CUnLockTask */
s32 CUnLockTask_Draw(void *arg0) {
    s32 temp_r0;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x18);
    if ((temp_r0 != 0) && (temp_r0 == 1)) {
        CUnLockMenu_Draw(M2C_FIELD(arg0, void **, 0x1C));
    }
    return 0;
}
