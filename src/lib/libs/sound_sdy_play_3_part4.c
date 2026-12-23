/* lib/libs/sound_sdy_play_3_part4.c  0x801EAF90-0x801EB0D8. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

u32 Sdy_GetIdNumber();
s32 Sdy_GetPlayerNo(void);
s32 Sdy_GetSoundIdClass(void);
s32 Sdy_GetSoundIdFlags(u32 soundId);

/* 801EAF90 size 0x3C guess: id number between 0x3A7 and 0x500 */
s32 Sdy_GetPlayerNo(void) {
    u32 temp_r3;

    temp_r3 = Sdy_GetIdNumber();
    if ((temp_r3 >= 0x3A7U) && (temp_r3 <= 0x500U)) {
        return 0;
    }
    return 0xFF;
}

/* 801EAFCC size 0x8C likely: maps id-number ranges to a class */
s32 Sdy_GetSoundIdClass(void) {
    u32 temp_r3;

    temp_r3 = Sdy_GetIdNumber();
    if ((temp_r3 >= 0x4F8U) && (temp_r3 <= 0x500U)) {
        return 4;
    }
    if ((temp_r3 >= 0x3C5U) && (temp_r3 <= 0x4F7U)) {
        return 5;
    }
    if (temp_r3 <= 0x1DU) {
        return 1;
    }
    if (((temp_r3 >= 0x3A7U) && (temp_r3 <= 0x3C4U)) || ((temp_r3 >= 0x1EU) && (temp_r3 <= 0x3A6U))) {
        return 2;
    }
    return 0xFF;
}

/* 801EB058 size 0x80 likely: builds a flag mask from id-number ranges */
#define Sdy_GetIdNumber ((u32 (*)(u32 soundId))Sdy_GetIdNumber)
/* Returns the flags of a sound, which follow from its id. Flag 1 marks sounds that order 0x1E stops, flag 0x10
 * marks sounds that may use the reverb. Both cover almost the same ranges. */
s32 Sdy_GetSoundIdFlags(u32 soundId) {
    u32 flags = 0;
    u32 number = Sdy_GetIdNumber(soundId);
    if (number >= 0x3A7 && number <= 0x4D3) {
        flags |= 1;
    }
    if (number >= 0xEA && number <= 0x3A6) {
        flags |= 1;
    }
    if (number >= 0x3A7 && number <= 0x4CC) {
        flags |= 0x10;
    }
    if (number >= 0xEA && number <= 0x3A6) {
        flags |= 0x10;
    }
    return flags;
}
#undef Sdy_GetIdNumber
