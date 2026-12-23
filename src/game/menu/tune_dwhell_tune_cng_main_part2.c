/* game/menu/tune_dwhell_tune_cng_main_part2.c  0x800DD474-0x800DD500. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CDwhellTuneCngMain_Draw(void *arg0);
void CDwhellTuneCngView_Create(void *arg0);
void CDwhellTuneCngView_Draw(void *arg0);
void CDwhellTuneCngView_Release(void *arg0);
s32 CDwhellTuneCngView_ctor(s32 arg0);
s32 CDwhellTuneCngView_dtor(s32 arg0, s32 arg1);
void __dl__FPv(s32 arg0);

/* 800DD474 size 0x8 proven: vtable slot +10 of RTTI class CDwhellTuneCngMain */
void CDwhellTuneCngMain_Draw(void *arg0) {
    CDwhellTuneCngView_Draw(M2C_FIELD(arg0, void **, 0xC));
}

/* 800DD47C size 0x30 tested: 0xd8 object, calls Create | live: reached by patching "li r4,1" to 2 at 800DC560 (unused "change" screen): first call on the new object, calls Create on it */
s32 CDwhellTuneCngView_ctor(s32 arg0) {
    CDwhellTuneCngView_Create((void *) arg0);
    return arg0;
}

/* 800DD4AC size 0x54 proven: Release then delete */
s32 CDwhellTuneCngView_dtor(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        CDwhellTuneCngView_Release((void *) arg0);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}
