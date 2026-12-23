extern MemHeap g_heapMEM1;

/* Returns the number of bytes in use in the MEM1 heap, headers included. */
u32 Memory_GetUsedMEM1(void) {
    MemHeap *heap = &g_heapMEM1;

    return heap->usedBytes;
}
