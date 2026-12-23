/* game/menu/menu_yes_no_window.c  0x800E7254-0x800E72D8. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

M2C_UNK CYesNoWindow_Create();
void CYesNoWindow_Release(s32 *arg0);
s32 CYesNoWindow_ctor(s32 arg0);
s32 CYesNoWindow_dtor(s32 arg0, s32 arg1);
void __dl__FPv(s32 arg0);

/* 800E7254 size 0x30 proven: calls Create, 0xc0 object */
s32 CYesNoWindow_ctor(s32 arg0) {
    CYesNoWindow_Create();
    return arg0;
}

/* 800E7284 size 0x54 proven: Release then delete */
s32 CYesNoWindow_dtor(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        CYesNoWindow_Release((s32 *) arg0);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}
