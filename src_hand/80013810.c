extern u8 g_memAllocator[];

/* Returns the global allocator object. */
void *Memory_GetAllocator(void) {
    return g_memAllocator;
}
