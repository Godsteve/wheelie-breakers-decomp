/* lib/libs/sound_sdy_heap.c  0x801E8B60-0x801E8B88. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

extern M2C_UNK(*Sdy_FreeFunc)();
extern s32 Sdy_AllocAlignFunc;
extern s32 Sdy_AllocFunc;
void Sdy_FreeToHeap(s32 arg0);
void Sdy_SetAllocAlignFunc(s32 arg0);
void Sdy_SetAllocFunc(s32 arg0);

/* 801E8B60 size 0x18 likely: calls 803B2830 */
void Sdy_FreeToHeap(s32 arg0) {
    if (arg0 != 0) {
        Sdy_FreeFunc();
    }
}

/* 801E8B78 size 0x8 likely: stores 803B2828 */
void Sdy_SetAllocFunc(s32 arg0) {
    Sdy_AllocFunc = arg0;
}

/* 801E8B80 size 0x8 likely: stores 803B282C */
void Sdy_SetAllocAlignFunc(s32 arg0) {
    Sdy_AllocAlignFunc = arg0;
}
