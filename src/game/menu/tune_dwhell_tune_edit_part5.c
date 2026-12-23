/* game/menu/tune_dwhell_tune_edit_part5.c  0x800CEC3C-0x800CEC54. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CDwhellTuneView_SetName(s32 arg0, s32 arg1);
void memcpy(u32 arg0, u32 arg1, s32 arg2);

/* 800CEC3C size 0x18 proven: copies 0x80 bytes to +118 */
void CDwhellTuneView_SetName(s32 arg0, s32 arg1) {
    if (arg1 != 0) {
        memcpy(arg0 + 0x118, (u32) arg1, 0x80);
    }
}
