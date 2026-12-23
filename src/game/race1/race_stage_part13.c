/* game/race1/race_stage_part13.c  0x80054EE8-0x80054F0C. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

s32 RaceAI_CompareSide(void *arg0, void *arg1);

/* 80054EE8 size 0x24 tested: live test: The machine code compares only +0x58. The reported lists show that this is the side offset and that +0x54 is the distance. | was RaceAI_CompareDistance */
s32 RaceAI_CompareSide(void *arg0, void *arg1) {
    f32 temp_f0;
    f32 temp_f1;

    temp_f1 = M2C_FIELD(arg0, f32 *, 0x58);
    temp_f0 = M2C_FIELD(arg1, f32 *, 0x58);
    if (temp_f1 < temp_f0) {
        return -1;
    }
    return temp_f1 > temp_f0;
}
