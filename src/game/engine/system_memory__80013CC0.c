/* game/engine/system_memory__80013CC0.c: __sinit_memory_cpp. Belongs to game/engine/system_memory.c, kept apart because its declarations differ from its neighbours'. */
/* 80013CC0 size 0x78 likely: static initialiser of the heap objects | live: not reached */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
extern "C" {
struct Heap { /* 0x24 bytes; MemHeap in engine.h counts the registration of the next one */
    u8 unk0[0x1C];
    void *treeRoot; /* 0x1C */
    s32 heapId; /* 0x20 */
};
void MemTree_ctor(void *self);
void MemTree_dtor(void *self, s16 inCharge);
void Memory_Init(void);
MemBlock *MemHeap_GetBlock(MemHeap *self, void *block);
void MemHeap_Free(MemHeap *self, void *block);
Heap *MemHeap_dtor(Heap *self, s16 inCharge);
void *__register_global_object(void *object, void *destructor, void *registration);
extern s32 g_memInitialized;
extern MemHeap g_heapMEM1;
extern MemHeap g_heapMEM2;
/* objects of memory.cpp in the order of .bss; each heap follows its entry in the list of global objects */
static void *heapMEM1Registration[3]; /* 0x00 */
static Heap heapMEM1; /* 0x0C */
static void *heapMEM2Registration[3]; /* 0x30 */
static Heap heapMEM2; /* 0x3C */
static inline void ConstructHeap(Heap *heap, void *registration) {
    MemTree_ctor(&heap->treeRoot);
    __register_global_object(heap, (void *)MemHeap_dtor, registration);
}
/* Start-up code of memory.cpp: builds the MEM1 and MEM2 heap objects and registers them for destruction at
 * program end. */
void __sinit_memory_cpp(void) {
    ConstructHeap(&heapMEM1, heapMEM1Registration);
    ConstructHeap(&heapMEM2, heapMEM2Registration);
}
}
#pragma cplusplus reset
