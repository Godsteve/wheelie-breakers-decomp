/* game/race2/data_game_data_part5.c  0x800950A0-0x800950BC. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

s32 GameData_CheckFlag880(GameData *self, s32 arg1);

/* 800950A0 size 0x1C proven: bit test in active slot +880 */
s32 GameData_CheckFlag880(GameData *self, s32 arg1) {
    return (self->activeSlot->progressFlags & arg1) != 0;
}
