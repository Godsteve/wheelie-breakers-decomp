/* game/menu/save_wii_remote_save_part2.c  0x800E0B2C-0x800E0BB0. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

M2C_UNK CWiiRemoteSaveView_Create();
void CWiiRemoteSaveView_Release(void *arg0);
s32 CWiiRemoteSaveView_ctor(s32 arg0);
s32 CWiiRemoteSaveView_dtor(s32 arg0, s32 arg1);
void __dl__FPv(s32 arg0);

/* 800E0B2C size 0x30 proven: calls Create */
s32 CWiiRemoteSaveView_ctor(s32 arg0) {
    CWiiRemoteSaveView_Create();
    return arg0;
}

/* 800E0B5C size 0x54 proven: Release then delete */
s32 CWiiRemoteSaveView_dtor(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        CWiiRemoteSaveView_Release((void *) arg0);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}
