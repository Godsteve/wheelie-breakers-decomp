#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4f.h"

void *memset(void *dst, int value, u32 size);

/* Splits a block of memory into texture records and links them into the free list of the view. Returns
 * BPC_ERR_BUSY when the view has records already. */
s32 BpcTexture_InitPool(BpcViewSlot *view, BpcTexture *pool, u32 size) {
    u32 count = size / sizeof(BpcTexture);
    u32 i;

    if (view->freeTextures != NULL || view->usedTextures != NULL) {
        return BPC_ERR_BUSY;
    }
    /* can never be true, because count comes from size */
    if (size < count * sizeof(BpcTexture)) {
        return BPC_ERR_SMALL;
    }
    memset(pool, 0, size);
    view->freeTextures = pool;
    for (i = 1; i < count; i++) {
        view->freeTextures[i - 1].next = &view->freeTextures[i];
    }
    view->freeTextures[i - 1].next = NULL;
    return BPC_OK;
}
