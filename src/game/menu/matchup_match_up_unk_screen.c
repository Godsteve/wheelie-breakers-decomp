/* game/menu/matchup_match_up_unk_screen.c  0x800FE5D8-0x800FE62C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CMatchUpUnkScreen_Release(void *arg0);
s32 CMatchUpUnkScreen_dtor(s32 arg0, s32 arg1);
void __dl__FPv(s32 arg0);

/* 800FE5D8 size 0x54 guess: object at CMatchUpTask+30, calls 800FE62C | live: not reached */
s32 CMatchUpUnkScreen_dtor(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        CMatchUpUnkScreen_Release((void *) arg0);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}
