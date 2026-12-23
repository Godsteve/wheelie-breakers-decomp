/* game/menu/tune_dwhell_tune_edit_part2.c  0x800CD8EC-0x800CD970. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CDwhellTuneView_Init(void *arg0);
void CDwhellTuneView_Release(void *arg0);
s32 CDwhellTuneView_ctor(s32 arg0);
s32 CDwhellTuneView_dtor(s32 arg0, s32 arg1);
void __dl__FPv(s32 arg0);

/* 800CD8EC size 0x30 tested: 0x220 object of edit main +8 | live: off: fields keep 4C, screen without models */
s32 CDwhellTuneView_ctor(s32 arg0) {
    CDwhellTuneView_Init((void *) arg0);
    return arg0;
}

/* 800CD91C size 0x54 tested: calls Release then delete | live: off: object not taken apart */
s32 CDwhellTuneView_dtor(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        CDwhellTuneView_Release((void *) arg0);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}
