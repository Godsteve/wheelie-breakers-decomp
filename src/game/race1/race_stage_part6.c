/* game/race1/race_stage_part6.c  0x80051878-0x800518B8. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

void __dl__FPv(s32 arg0);
s32 dtor_80051878(s32 arg0, s32 arg1);

/* 80051878 size 0x40 guess: only deletes itself; used by exception tables only | live: not reached */
s32 dtor_80051878(s32 arg0, s32 arg1) {
    if ((arg0 != 0) && (arg1 > 0)) {
        __dl__FPv(arg0);
    }
    return arg0;
}
