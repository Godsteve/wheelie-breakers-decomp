void *MEMAllocFromExpHeapEx(void *heap, u32 size, s32 align);

/* the allocate function of an allocator that works on an expanded heap */
void *AllocatorAllocForExpHeap_(MEMAllocator *allocator, u32 size) {
    return MEMAllocFromExpHeapEx(allocator->pHeap, size, (s32)allocator->heapParam1);
}
