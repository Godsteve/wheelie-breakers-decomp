void *Memory_AllocAlignedMEM2(u32 size, u32 align);

/* Memory function for the link to the Nintendo DS: takes a block from the second Wii memory (MEM2), aligned to
 * 32 bytes. */
void *DsLink_Alloc(u32 size) {
    return Memory_AllocAlignedMEM2(size, 0x20);
}
