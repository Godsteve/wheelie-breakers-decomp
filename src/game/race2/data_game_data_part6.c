/* game/race2/data_game_data_part6.c  0x80096108-0x80096134. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

s32 GameData_GetUnlockCount(GameData *self, u32 kindMask);

/* 80096108 size 0x2C proven: getter 3554 */
/* Returns how many unlock messages are waiting. The loop looks for the kind in the mask, but its result is not
 * used. */
s32 GameData_GetUnlockCount(GameData *self, u32 kindMask) {
    s32 kind;

    for (kind = 0; kind < 17; kind++) {
        if ((1 << kind) & kindMask) {
            break;
        }
    }
    return self->unlockCount;
}
