/* lib/libs/sound_sdy_heap__801E8B40.c: Sdy_AllocFromHeap_Align. Belongs to lib/libs/sound_sdy_heap.c, kept apart because its declarations differ from its neighbours'. */
/* 801E8B40 size 0x20 likely: calls 803B282C */
#include "wb/libs.h"

extern void *(*Sdy_AllocAlignFunc)(u32 size, s32 align);

/* Allocates aligned memory through the function that the game has given to the sound driver. Returns NULL when
 * there is no such function. */
void *Sdy_AllocFromHeap_Align(u32 size, s32 align) {
    if (Sdy_AllocAlignFunc == NULL) {
        return NULL;
    }
    return Sdy_AllocAlignFunc(size, align);
}
