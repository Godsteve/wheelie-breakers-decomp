/* lib/libs/rvl_sdk_seq_seq_part2.c  0x801E3114-0x801E3124. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

s32 HBMSEQGetState(void *arg0);
void HBMSEQSetVolume(s32 arg0);
M2C_UNK HBMSYNSetMasterVolume(s32);

/* 801E3114 size 0x8 likely: position in the library object order, behaviour and call structure */
s32 HBMSEQGetState(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 4);
}

/* 801E311C size 0x8 likely: shifts by 16 into synth master volume */
void HBMSEQSetVolume(s32 arg0) {
    HBMSYNSetMasterVolume(arg0 + 0x14);
}
