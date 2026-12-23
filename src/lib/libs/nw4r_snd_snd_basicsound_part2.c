/* lib/libs/nw4r_snd_snd_basicsound_part2.c  0x801FC220-0x801FC254. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void nw4r_snd_BasicSound_UpdateMoveValue(void *arg0);

/* 801FC220 size 0x34 likely: vtable 802A2E60, object order, behaviour */
void nw4r_snd_BasicSound_UpdateMoveValue(void *arg0) {
    s32 temp_r4;
    s32 temp_r4_2;

    temp_r4 = M2C_FIELD(arg0, s32 *, 0x64);
    if (temp_r4 < (s32) M2C_FIELD(arg0, s32 *, 0x60)) {
        M2C_FIELD(arg0, s32 *, 0x64) = (s32) (temp_r4 + 1);
    }
    temp_r4_2 = M2C_FIELD(arg0, s32 *, 0xA0);
    if (temp_r4_2 < (s32) M2C_FIELD(arg0, s32 *, 0x9C)) {
        M2C_FIELD(arg0, s32 *, 0xA0) = (s32) (temp_r4_2 + 1);
    }
}
