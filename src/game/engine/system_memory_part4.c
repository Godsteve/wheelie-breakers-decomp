/* game/engine/system_memory_part4.c  0x80013A98-0x80013CC0. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void MemAllocator_Alloc(void *arg0, s32 arg1);
void MemAllocator_Free(void *arg0, s32 arg1);
void *MemHeap_Alloc(MemHeap *self, s32 arg1, s32 arg2);
void MemHeap_Free(MemHeap *self, void *arg1);
s32 Memory_AllocAlignedMEM2(s32 arg0, s32 arg1);
void Memory_AllocMEM2(s32 arg0);
s32 Memory_FreeMEM2(s32 arg0);
void Memory_FreeMEM2Callback(s32 arg0);
void Memory_Init(void);
extern MemHeap g_heapMEM1;
extern MemHeap g_heapMEM2;
extern s32 g_memInitialized;

/* 80013A98 size 0x4C proven: allocates from heap 2000 */
void Memory_AllocMEM2(s32 arg0) {
    if ((s32) g_memInitialized == 0) {
        Memory_Init();
    }
    MemHeap_Alloc(&g_heapMEM2, arg0, 0x20);
}

/* 80013AE4 size 0x4C proven: frees to heap 2000 */
s32 Memory_FreeMEM2(s32 arg0) {
    if ((s32) g_memInitialized == 0) {
        Memory_Init();
    }
    MemHeap_Free(&g_heapMEM2, (void *) arg0);
    return 1;
}

/* 80013B30 size 0x58 proven: heap 2000 with alignment argument */
s32 Memory_AllocAlignedMEM2(s32 arg0, s32 arg1) {
    if ((s32) g_memInitialized == 0) {
        Memory_Init();
    }
    return MemHeap_Alloc(&g_heapMEM2, arg0, arg1);
}

/* 80013B88 size 0x48 likely: only referenced through a callback table | live: ran only where expected */
void Memory_FreeMEM2Callback(s32 arg0) {
    if ((s32) g_memInitialized == 0) {
        Memory_Init();
    }
    MemHeap_Free(&g_heapMEM2, (void *) arg0);
}

/* 80013BD0 size 0x7C proven: slot 0 of the allocator function table 803B2980 */
void MemAllocator_Alloc(void *arg0, s32 arg1) {
    if ((s32) g_memInitialized == 0) {
        Memory_Init();
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 8) == 0) {
        MemHeap_Alloc(&g_heapMEM1, arg1, 0x20);
        return;
    }
    MemHeap_Alloc(&g_heapMEM2, arg1, 0x20);
}

/* 80013C4C size 0x74 proven: slot 1 of the allocator function table 803B2980 */
void MemAllocator_Free(void *arg0, s32 arg1) {
    if ((s32) g_memInitialized == 0) {
        Memory_Init();
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 8) == 0) {
        MemHeap_Free(&g_heapMEM1, (void *) arg1);
        return;
    }
    MemHeap_Free(&g_heapMEM2, (void *) arg1);
}
