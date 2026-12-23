void LCLoadBlocks(void *dest, void *source, u32 blockCount);

/* Orders blocks of main memory to be copied into the locked cache, the fast memory inside the processor. */
void nw4r_ut_LC_LoadBlocks(void *dest, void *source, u32 blockCount) {
    LCLoadBlocks(dest, source, blockCount);
}
