/* game/race2/menu_strap_menu_task_part4.c  0x80097414-0x80097484. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

s32 CStrapMenuTask_OnInit(void *arg0);
void StrapFiles_Load(StrapFiles *self);
StrapFiles *StrapFiles_ctor(StrapFiles *self);
s32 StrapMenu_ctor(void *arg0);
s32 operator_new(s32 arg0, s32 arg1);

/* 80097414 size 0x70 proven: vtable+30 */
s32 CStrapMenuTask_OnInit(void *arg0) {
    s32 var_r3;
    s32 var_r3_2;

    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    var_r3 = operator_new(0x23C, 0);
    if (var_r3 != 0) {
        var_r3 = StrapMenu_ctor((void *) var_r3);
    }
    M2C_FIELD(arg0, s32 *, 0x1C) = var_r3;
    var_r3_2 = operator_new(0xC, 0);
    if (var_r3_2 != 0) {
        var_r3_2 = StrapFiles_ctor((StrapFiles *) var_r3_2);
    }
    M2C_FIELD(arg0, s32 *, 0x20) = var_r3_2;
    StrapFiles_Load((StrapFiles *) var_r3_2);
    return 0;
}
