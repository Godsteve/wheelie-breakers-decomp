#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4f.h"

extern BpcKey *sBpcKeyBlockFreeList;
void *memset(void *dst, int value, u32 size);

/* Splits a block of memory into the pool of key blocks and links them into the list of free ones. Returns
 * BPC_ERR_BUSY when the pool exists already. */
s32 BpcKeyBlock_InitPool(BpcKey *pool, u32 size) {
    u32 count = size / sizeof(BpcKey);
    u32 i;

    if (sBpcKeyBlockFreeList != NULL) {
        return BPC_ERR_BUSY;
    }
    memset(pool, 0, count * sizeof(BpcKey));
    sBpcKeyBlockFreeList = pool;
    for (i = 1; i < count; i++) {
        sBpcKeyBlockFreeList[i - 1].next = &sBpcKeyBlockFreeList[i];
    }
    sBpcKeyBlockFreeList[i - 1].next = NULL;
    return BPC_OK;
}
