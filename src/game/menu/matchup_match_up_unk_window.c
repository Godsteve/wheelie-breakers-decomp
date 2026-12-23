/* game/menu/matchup_match_up_unk_window.c  0x800F7794-0x800F77E8. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CMatchUpUnkWindow_Release(void *arg0);
s32 CMatchUpUnkWindow_dtor(s32 arg0, s32 arg1);
void __dl__FPv(s32 arg0);

/* 800F7794 size 0x54 guess: object at CMatchUpTask+2c, calls 800F77E8 | live: not reached */
s32 CMatchUpUnkWindow_dtor(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        CMatchUpUnkWindow_Release((void *) arg0);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}
