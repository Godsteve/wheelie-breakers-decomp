#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 rand(void);
#include "wb/lib_r4f.h"

extern BpcNode *sBpcInstanceFreeList;
extern s32 sBpcInstanceUsedCount;
s32 BpcEmitter_InitPool(void *pool, u32 size);
void *memset(void *dst, int value, u32 size);

/* Splits a block of memory into the pool of running nodes and, behind it, the pool of emitters, with the same
 * number of each. Returns BPC_ERR_BUSY when the pool exists already. */
s32 BpcInstance_InitPool(BpcNode *pool, u32 size) {
    /* one emitter for each node */
    u32 count = size / (sizeof(BpcNode) + sizeof(BpcGenerator));
    u32 i;

    if (sBpcInstanceFreeList != NULL) {
        return BPC_ERR_BUSY;
    }
    memset(pool, 0, count * sizeof(BpcNode));
    sBpcInstanceFreeList = pool;
    /* link all nodes into the list of free ones */
    for (i = 1; i < count; i++) {
        sBpcInstanceFreeList[i - 1].nextFree = &sBpcInstanceFreeList[i];
    }
    sBpcInstanceFreeList[i - 1].nextFree = NULL;
    return BpcEmitter_InitPool(pool + count, count * sizeof(BpcGenerator));
}
