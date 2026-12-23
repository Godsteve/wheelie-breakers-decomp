/* game/menu/race_race_card_motion_part3.c  0x800E2550-0x800E2584. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CRaceCardMotion_IsFinished(void *arg0);

/* 800E2550 size 0x34 tested: frame > end+1 | live: forced 0: counter ran to 210 and the effect stayed active; forced 1: it was removed at frame 21; real 1 comes at frame 62 with length 60 */
s32 CRaceCardMotion_IsFinished(void *arg0) {
    if (((s32) M2C_FIELD(arg0, s32 *, 0x48) > (s32) (M2C_FIELD(M2C_FIELD(arg0, void **, 4), s16 *, 2) + 1)) && ((s32) M2C_FIELD(arg0, u8 *, 0x78) == 0)) {
        return 1;
    }
    return 0;
}
