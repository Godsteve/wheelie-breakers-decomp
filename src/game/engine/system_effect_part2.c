/* game/engine/system_effect_part2.c  0x8002395C-0x8002398C. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void Effect_SetLoop(void **arg0, s32 arg1);

/* 8002395C size 0x30 tested: live test: Repeated live. With flag 0x10000 set, the boost flame was still unfinished after 6 s. After a call with 0, flag 0x4000 appeared within 4 s and Effect_IsFinished returned 1. Every caller set */
void Effect_SetLoop(void **arg0, s32 arg1) {
    void *temp_r3;
    void *temp_r3_2;

    if (arg1 != 0) {
        temp_r3 = *arg0;
        M2C_FIELD(temp_r3, s32 *, 4) = (s32) (M2C_FIELD(temp_r3, s32 *, 4) | 0x10000);
        return;
    }
    temp_r3_2 = *arg0;
    M2C_FIELD(temp_r3_2, s32 *, 4) = (s32) (M2C_FIELD(temp_r3_2, s32 *, 4) & 0xFFFEFFFF);
}
