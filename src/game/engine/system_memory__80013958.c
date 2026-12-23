/* game/engine/system_memory__80013958.c: __dl__FPv. Belongs to game/engine/system_memory.c, kept apart because its declarations differ from its neighbours'. */
/* 80013958 size 0xA0 proven: called from all deleting destructors when flag > 0 */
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

/* C++ delete: gives the memory back to the heap it came from. The memory system is started first if needed. */
void operator delete(void *p) throw() {
    if (!g_memInitialized) {
        Memory_Init();
    }
    /* Heap id 1000 is the MEM1 heap; everything else belongs to MEM2. */
    if (MemHeap_GetBlock(&g_heapMEM1, p)->heapId == 1000) {
        MemHeap_Free(&g_heapMEM1, p);
    } else {
        MemHeap_Free(&g_heapMEM2, p);
    }
}
#pragma cplusplus reset
