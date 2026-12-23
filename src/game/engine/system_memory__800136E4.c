/* game/engine/system_memory__800136E4.c: Memory_Init. Belongs to game/engine/system_memory.c, kept apart because its declarations differ from its neighbours'. */
/* 800136E4 size 0xE8 proven: builds two heaps from OSGetMEM1/MEM2 arenas, ids 1000 and 2000 */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
extern "C" {
typedef struct MemAllocator { const void *funcs; void *heap; s32 heapId; s32 unkC; } MemAllocator; /* MEMAllocator */
struct Heap { /* 0x24 bytes; MemHeap in engine.h counts the registration of the next one */
    u8 unk0[0x1C];
    void *treeRoot; /* 0x1C */
    s32 heapId; /* 0x20 */
};
extern s32 g_memInitialized;
extern const void *const s_memAllocatorFuncs[2]; /* MemAllocator_Alloc, MemAllocator_Free */
void *OSGetMEM1ArenaLo(void);
void *OSGetMEM1ArenaHi(void);
void *OSGetMEM2ArenaLo(void);
void *OSGetMEM2ArenaHi(void);
void OSSetMEM1ArenaLo(void *lo);
void OSSetMEM2ArenaLo(void *lo);
void MemHeap_Init(Heap *self, u32 size, void *start, s32 align);
/* objects of memory.cpp in the order of .bss */
static void *heapMEM1Registration[3]; /* 0x00 */
static Heap heapMEM1; /* 0x0C */
static void *heapMEM2Registration[3]; /* 0x30 */
static Heap heapMEM2; /* 0x3C */
static MemAllocator allocatorMEM1; /* 0x60 */
static MemAllocator allocatorMEM2; /* 0x70 */
static inline void Heap_Setup(Heap *self, u32 size, void *start, s32 heapId) {
    MemHeap_Init(self, size, start, 32);
    self->heapId = heapId;
}
static inline void MemAllocator_Setup(MemAllocator *self, s32 heapId) {
    self->funcs = s_memAllocatorFuncs;
    self->heapId = heapId;
}
void MemTree_ctor(void *self);
Heap *MemHeap_dtor(Heap *self, s16 inCharge);
void *__register_global_object(void *object, void *destructor, void *registration);
static inline void ConstructHeap(Heap *heap, void *registration) {
    MemTree_ctor(&heap->treeRoot);
    __register_global_object(heap, (void *)MemHeap_dtor, registration);
}
void Memory_Init(void) {
    void *lo;
    void *hi;

    if (!g_memInitialized) {
        g_memInitialized = 1;
        lo = OSGetMEM1ArenaLo();
        hi = OSGetMEM1ArenaHi();
        Heap_Setup(&heapMEM1, (u8 *)hi - (u8 *)lo, lo, 1000);
        OSSetMEM1ArenaLo(hi);
        lo = OSGetMEM2ArenaLo();
        hi = OSGetMEM2ArenaHi();
        Heap_Setup(&heapMEM2, (u8 *)hi - (u8 *)lo, lo, 2000);
        OSSetMEM2ArenaLo(hi);
        MemAllocator_Setup(&allocatorMEM1, 0);
        MemAllocator_Setup(&allocatorMEM2, 1);
    }
}
/* the other user of these objects in the file: static initialization */
static void InitGlobals(void) {
    ConstructHeap(&heapMEM1, heapMEM1Registration);
    ConstructHeap(&heapMEM2, heapMEM2Registration);
}
}
#pragma cplusplus reset
