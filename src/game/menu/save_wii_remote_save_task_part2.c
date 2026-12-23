/* game/menu/save_wii_remote_save_task_part2.c  0x800E18AC-0x800E18F8. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CWiiRemoteSaveTask_Init(void *arg0);
void CWiiRemoteSave_Load(void *arg0);
void *CWiiRemoteSave_ctor(void *arg0);
s32 operator_new(s32 arg0, s32 arg1);

/* 800E18AC size 0x4C proven: vtable slot +30 of RTTI class CWiiRemoteSaveTask */
s32 CWiiRemoteSaveTask_Init(void *arg0) {
    s32 var_r3;

    var_r3 = operator_new(0x90, 1);
    if (var_r3 != 0) {
        var_r3 = CWiiRemoteSave_ctor((void *) var_r3);
    }
    M2C_FIELD(arg0, s32 *, 0x18) = var_r3;
    CWiiRemoteSave_Load((void *) var_r3);
    return 0;
}
