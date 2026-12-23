/* game/menu/story_gp_inter_task_part6.c  0x800F2770-0x800F27AC. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CGPInterMenu_Draw(void *arg0);
s32 CGPInterTask_Draw(void *arg0);

/* 800F2770 size 0x3C proven: vtable slot +68 of RTTI class CGPInterTask */
s32 CGPInterTask_Draw(void *arg0) {
    s32 temp_r0;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x18);
    if ((temp_r0 != 0) && (temp_r0 == 1)) {
        CGPInterMenu_Draw(M2C_FIELD(arg0, void **, 0x1C));
    }
    return 0;
}
