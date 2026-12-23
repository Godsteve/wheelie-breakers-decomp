/* game/race1/race_race_ai_ctrl_part5.c  0x8005B270-0x8005B2B0. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

s32 CRaceBikeCtrlBase_dtor(CRaceBikeCtrlBase *self, s32 arg1);
void __dl__FPv(s32 arg0);

/* 8005B270 size 0x40 likely: deletes itself; called for both controller types | live: ran only where expected */
s32 CRaceBikeCtrlBase_dtor(CRaceBikeCtrlBase *self, s32 arg1) {
    if ((self != NULL) && (arg1 > 0)) {
        __dl__FPv((s32) self);
    }
    return (s32) self;
}
