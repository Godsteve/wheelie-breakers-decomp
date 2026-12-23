/* game/story/menu_profileview.c  0x800A6EFC-0x800A6F7C. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

s32 GameData_IsSlotUsed(s32, s32);
M2C_UNK GameData_SelectSlot(s32, s32);
u8 ProfileSelectView_IsItemEnabled(s32 arg0, s32 arg1);
extern s32 gGameData;

/* 800A6EFC size 0x80 tested: item 0 needs an empty profile slot (800963B0) | live: all 5 slots used: Create Profile is grey, flag 0 and A is refused; off: A refused. For item 0 it also selects the first empty slot */
u8 ProfileSelectView_IsItemEnabled(s32 arg0, s32 arg1) {
    s32 var_r31;

    if (arg1 == 0) {
        var_r31 = 0;
loop_2:
        if (GameData_IsSlotUsed(gGameData, var_r31) == 0) {
            GameData_SelectSlot(gGameData, var_r31);
        } else {
            var_r31 += 1;
            if (var_r31 < 5) {
                goto loop_2;
            }
        }
    }
    return M2C_FIELD((arg0 + arg1), u8 *, 0x160);
}
