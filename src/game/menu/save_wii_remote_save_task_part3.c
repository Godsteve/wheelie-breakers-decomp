/* game/menu/save_wii_remote_save_task_part3.c  0x800E1998-0x800E19C8. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CWiiRemoteSaveTask_Draw(void *arg0);
s32 CWiiRemoteSaveTask_ExecChild(void);
void CWiiRemoteSave_Draw(void *arg0);

/* 800E1998 size 0x28 proven: vtable slot +68 of RTTI class CWiiRemoteSaveTask */
s32 CWiiRemoteSaveTask_Draw(void *arg0) {
    CWiiRemoteSave_Draw(M2C_FIELD(arg0, void **, 0x18));
    return 0;
}

/* 800E19C0 size 0x8 proven: vtable slot +70 of RTTI class CWiiRemoteSaveTask */
s32 CWiiRemoteSaveTask_ExecChild(void) {
    return 0;
}
