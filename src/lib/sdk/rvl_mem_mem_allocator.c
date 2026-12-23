/* lib/sdk/rvl_mem_mem_allocator.c  0x80167BF4-0x80167C0C. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"

void *AllocatorAllocForExpHeap_(MEMAllocator *allocator, u32 size);
void AllocatorFreeForExpHeap_(void *arg0);
void *MEMAllocFromExpHeapEx(void *heap, u32 size, s32 align);
M2C_UNK MEMFreeToExpHeap(s32);

/* 80167BF4 size 0x10 proven: MEMAllocFromExpHeapEx */
/* the allocate function of an allocator that works on an expanded heap */
void *AllocatorAllocForExpHeap_(MEMAllocator *allocator, u32 size) {
    return MEMAllocFromExpHeapEx(allocator->pHeap, size, (s32)allocator->heapParam1);
}

/* 80167C04 size 0x8 proven: MEMFreeToExpHeap */
void AllocatorFreeForExpHeap_(void *arg0) {
    MEMFreeToExpHeap(M2C_FIELD(arg0, s32 *, 4));
}
