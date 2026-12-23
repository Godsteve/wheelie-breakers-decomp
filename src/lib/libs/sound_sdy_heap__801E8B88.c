/* lib/libs/sound_sdy_heap__801E8B88.c: Sdy_SetFreeFunc. Belongs to lib/libs/sound_sdy_heap.c, kept apart because its declarations differ from its neighbours'. */
/* 801E8B88 size 0x8 likely: stores 803B2830 */
#include "wb/libs.h"

extern s32 Sdy_FreeFunc;

void Sdy_SetFreeFunc(s32 arg0) {
    Sdy_FreeFunc = arg0;
}
