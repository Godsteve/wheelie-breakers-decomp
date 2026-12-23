/* game/engine/system_memory_part2.c  0x800136B8-0x800136E4. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void MemHeap_Free(MemHeap *self, void *arg1);
s32 MemHeap_GetBlock(MemHeap *self, void *arg1);

/* 800136B8 size 0x24 proven: sets block state 2 and queues it on the pending list */
void MemHeap_Free(MemHeap *self, void *arg1) {
    MemBlock *temp_r4;

    if (arg1 != NULL) {
        temp_r4 = M2C_FIELD(arg1, MemBlock **, -4);
        temp_r4->state = 2;
        temp_r4->nextPending = self->pendingFree;
        self->pendingFree = temp_r4;
    }
}

/* 800136DC size 0x8 proven: reads block pointer stored at user pointer - 4 */
s32 MemHeap_GetBlock(MemHeap *self, void *arg1) {
    return M2C_FIELD(arg1, s32 *, -4);
}
