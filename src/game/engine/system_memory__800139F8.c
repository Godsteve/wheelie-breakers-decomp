/* game/engine/system_memory__800139F8.c: operator_delete_array. Belongs to game/engine/system_memory.c, kept apart because its declarations differ from its neighbours'. */
/* 800139F8 size 0xA0 proven: same body as operator_delete, used for arrays */
#include "wb/engine.h"

#pragma cplusplus on
extern "C" {
extern s32 g_memInitialized;
extern MemHeap g_heapMEM1;
extern MemHeap g_heapMEM2;
void Memory_Init(void);
MemBlock *MemHeap_GetBlock(MemHeap *heap, void *data);
void MemHeap_Free(MemHeap *heap, void *data);
}

/* C++ delete[]: the same work as the normal delete. Heap id 1000 is MEM1, every other id is MEM2. */
extern "C" void operator_delete_array(void *p) throw() {
    if (!g_memInitialized) {
        Memory_Init();
    }
    if (MemHeap_GetBlock(&g_heapMEM1, p)->heapId == 1000) {
        MemHeap_Free(&g_heapMEM1, p);
    } else {
        MemHeap_Free(&g_heapMEM2, p);
    }
}
#pragma cplusplus reset
