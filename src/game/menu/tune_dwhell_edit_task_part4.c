/* game/menu/tune_dwhell_edit_task_part4.c  0x80116D58-0x80116D94. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CDWhellEditMenu_Draw(void *arg0);
s32 CDWhellEditTask_Draw(void *arg0);

/* 80116D58 size 0x3C proven: vtable slot +68 of RTTI class CDWhellEditTask */
s32 CDWhellEditTask_Draw(void *arg0) {
    s32 temp_r0;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x18);
    if ((temp_r0 != 0) && (temp_r0 == 1)) {
        CDWhellEditMenu_Draw(M2C_FIELD(arg0, void **, 0x1C));
    }
    return 0;
}
