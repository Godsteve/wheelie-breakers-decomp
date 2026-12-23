/* game/engine/system_memory__80013D38.c: MemHeap_dtor. Belongs to game/engine/system_memory.c, kept apart because its declarations differ from its neighbours'. */
/* 80013D38 size 0xC8 proven: deleting destructor, destroys the block tree at +1C */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
extern "C" {
void MemTree_ctor(void *self);
void MemTree_dtor(void *self, s16 inCharge);
void Memory_Init(void);
MemBlock *MemHeap_GetBlock(MemHeap *self, void *block);
void MemHeap_Free(MemHeap *self, void *block);
MemHeap *MemHeap_dtor(MemHeap *self, s16 inCharge);
void *__register_global_object(void *object, void *destructor, void *registration);
extern s32 g_memInitialized;
extern MemHeap g_heapMEM1;
extern MemHeap g_heapMEM2;
static inline void MemoryFree(void *block) throw() {
    if (!g_memInitialized) {
        Memory_Init();
    }
    if (MemHeap_GetBlock(&g_heapMEM1, block)->heapId == 1000) {
        MemHeap_Free(&g_heapMEM1, block);
    } else {
        MemHeap_Free(&g_heapMEM2, block);
    }
}
/* Destructor of a heap: destroys its tree of free blocks. The heap object itself is freed only when inCharge is
 * above 0. */
MemHeap *MemHeap_dtor(MemHeap *self, s16 inCharge) {
    if (self != NULL) {
        MemTree_dtor(&self->treeRoot, -1);
        if (inCharge > 0) {
            MemoryFree(self);
        }
    }
    return self;
}
}
#pragma cplusplus reset
