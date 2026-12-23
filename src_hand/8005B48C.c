void *Memory_AllocAlignedMEM2(u32 size, s32 align);

/* Gets memory for the sound library: from MEM2, at an address that is a multiple of 32. */
void *SoundManager_Alloc(u32 size) {
    return Memory_AllocAlignedMEM2(size, 32);
}
