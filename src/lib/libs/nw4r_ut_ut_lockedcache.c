/* lib/libs/nw4r_ut_ut_lockedcache.c  0x80217614-0x80217620. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void LCLoadBlocks(void *dest, void *source, u32 blockCount);
M2C_UNK LCStoreBlocks();
M2C_UNK LCStoreData();
void StoreBlocks__Q34nw4r2ut2LCFPvPvUl(void);
void nw4r_ut_LC_LoadBlocks(void *dest, void *source, u32 blockCount);
void nw4r_ut_LC_StoreData(void);

/* 80217614 size 0x4 likely: tail call LCLoadBlocks */
/* Orders blocks of main memory to be copied into the locked cache, the fast memory inside the processor. */
void nw4r_ut_LC_LoadBlocks(void *dest, void *source, u32 blockCount) {
    LCLoadBlocks(dest, source, blockCount);
}

/* 80217618 size 0x4 exact match: tail call LCStoreBlocks */
void StoreBlocks__Q34nw4r2ut2LCFPvPvUl(void) {
    LCStoreBlocks();
}

/* 8021761C size 0x4 likely: tail call LCStoreData */
void nw4r_ut_LC_StoreData(void) {
    LCStoreData();
}
