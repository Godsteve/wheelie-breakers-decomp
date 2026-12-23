/* lib/libs/sound_sdy_play_3_part3.c  0x801E9BBC-0x801E9BCC. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

s32 Sdy_IsInvalidPointer(s32 arg0);

/* 801E9BBC size 0x10 guess: null check */
s32 Sdy_IsInvalidPointer(s32 arg0) {
    return -((arg0 == 0) & 1);
}
