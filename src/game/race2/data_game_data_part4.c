/* game/race2/data_game_data_part4.c  0x80094AE4-0x80094AF4. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

s32 GameData_GetRemoteProfile(s32 arg0, s32 arg1);

/* 80094AE4 size 0x10 likely: 5980 + n | live: ran only where expected */
s32 GameData_GetRemoteProfile(s32 arg0, s32 arg1) {
    return arg0 + (arg1 * 0x86C) + 0x5980;
}
