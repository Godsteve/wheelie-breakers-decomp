/* game/menu/tune_destiny_draw_task_part2.c  0x800DBF28-0x800DBF7C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CDestinyDrawTask_Init(void *arg0);
void CDestinyDraw_Load(void *arg0);
s32 CDestinyDraw_ctor(void *arg0);
s32 operator_new(s32 arg0, s32 arg1);

/* 800DBF28 size 0x54 proven: vtable slot +30 of RTTI class CDestinyDrawTask */
s32 CDestinyDrawTask_Init(void *arg0) {
    s32 var_r3;

    var_r3 = operator_new(0x34, 1);
    if (var_r3 != 0) {
        var_r3 = CDestinyDraw_ctor((void *) var_r3);
    }
    M2C_FIELD(arg0, s32 *, 0x18) = var_r3;
    CDestinyDraw_Load((void *) var_r3);
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    return 0;
}
