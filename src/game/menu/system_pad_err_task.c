/* game/menu/system_pad_err_task.c  0x8011D258-0x8011D2B0. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void *CLwTask_dtor(void *arg0, s32 arg1);
s32 CPadErrTask_dtor(CPadErrTask *self, s32 arg1);
void __dl__FPv(s32 arg0);

/* 8011D258 size 0x58 proven: vtable slot +08 of RTTI class CPadErrTask */
s32 CPadErrTask_dtor(CPadErrTask *self, s32 arg1) {
    if (self != NULL) {
        CLwTask_dtor(self, 0);
        if (arg1 > 0) {
            __dl__FPv((s32) self);
        }
    }
    return (s32) self;
}
