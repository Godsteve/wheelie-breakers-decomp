/* game/menu/system_pad_err_task_part2.c  0x8011D364-0x8011D3C8. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CPadErrTask_Init(CPadErrTask *self);
void *File_ctorPriority(void *arg0, s32 arg1, s32 arg2, s8 arg3);
s32 operator_new(s32 arg0, s32 arg1);

/* 8011D364 size 0x64 proven: vtable slot +30 of RTTI class CPadErrTask */
s32 CPadErrTask_Init(CPadErrTask *self) {
    s32 var_r3;

    var_r3 = operator_new(0x10C, 1);
    if (var_r3 != 0) {
        var_r3 = File_ctorPriority((void *) var_r3, (s32) "/Error/E/Errormenu.brres", 1, 1);
    }
    M2C_FIELD(self, s32 *, 0x14) = var_r3;
    self->unk24_[0] = 0;
    self->unk1C_[1] = 0;
    return 0;
}
