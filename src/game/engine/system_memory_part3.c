/* game/engine/system_memory_part3.c  0x800137CC-0x80013958. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void *MemHeap_Alloc(MemHeap *self, s32 arg1, s32 arg2);
void MemHeap_ProcessFrees(MemHeap *self);
void *Memory_GetAllocator(void);
u32 Memory_GetUsedMEM1(void);
void Memory_Init(void);
void Memory_ProcessFrees(void);
void *__nw__FUl(s32 arg0);
extern MemHeap g_heapMEM1;
extern MemHeap g_heapMEM2;
extern u8 g_memAllocator[];
extern s32 g_memInitialized;
s32 operator_new(s32 arg0, s32 arg1);
s32 operator_new_array(s32 arg0, s32 arg1);

/* 800137CC size 0x34 proven: runs MemHeap_ProcessFrees on both heaps each frame */
void Memory_ProcessFrees(void) {
    MemHeap_ProcessFrees(&g_heapMEM1);
    MemHeap_ProcessFrees(&g_heapMEM2);
}

/* 80013800 size 0x10 likely: returns used bytes of the first heap | live: ran only where expected */
/* Returns the number of bytes in use in the MEM1 heap, headers included. */
u32 Memory_GetUsedMEM1(void) {
    MemHeap *heap = &g_heapMEM1;

    return heap->usedBytes;
}

/* 80013810 size 0xC proven: returns 802A4DE0, passed as MEMAllocator to g3d constructors */
/* Returns the global allocator object. */
void *Memory_GetAllocator(void) {
    return g_memAllocator;
}

/* 8001381C size 0x4C proven: allocates from heap 1000 */
void *__nw__FUl(s32 arg0) {
    if ((s32) g_memInitialized == 0) {
        Memory_Init();
    }
    return MemHeap_Alloc(&g_heapMEM1, arg0, 0x20);
}

/* 80013868 size 0x78 proven: (size, useMEM2), 356 callers, always followed by a constructor */
s32 operator_new(s32 arg0, s32 arg1) {
    if ((s32) g_memInitialized == 0) {
        Memory_Init();
    }
    if (arg1 != 0) {
        return MemHeap_Alloc(&g_heapMEM2, arg0, 0x20);
    }
    return MemHeap_Alloc(&g_heapMEM1, arg0, 0x20);
}

/* 800138E0 size 0x78 proven: same body as operator_new, used for arrays */
s32 operator_new_array(s32 arg0, s32 arg1) {
    if ((s32) g_memInitialized == 0) {
        Memory_Init();
    }
    if (arg1 != 0) {
        return MemHeap_Alloc(&g_heapMEM2, arg0, 0x20);
    }
    return MemHeap_Alloc(&g_heapMEM1, arg0, 0x20);
}
