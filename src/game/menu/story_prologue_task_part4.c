/* game/menu/story_prologue_task_part4.c  0x800D4EA0-0x800D4EFC. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CLwGraphics_SetClearColor(void *arg0, s8 arg1, u8 arg2, u8 arg3);
s32 CPrologueTask_Init(void *arg0);
void *CPrologue_ctor(void *arg0);
extern void *g_graphics;
s32 operator_new(s32 arg0, s32 arg1);

/* 800D4EA0 size 0x5C proven: vtable slot +30 of RTTI class CPrologueTask */
s32 CPrologueTask_Init(void *arg0) {
    s32 var_r3;

    var_r3 = operator_new(0x48, 1);
    if (var_r3 != 0) {
        var_r3 = CPrologue_ctor((void *) var_r3);
    }
    M2C_FIELD(arg0, s32 *, 0x18) = var_r3;
    CLwGraphics_SetClearColor(g_graphics, 0, 0U, 0U);
    return 0;
}
