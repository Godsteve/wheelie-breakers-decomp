/* lib/libs/middleware_particle_bpc_def__801C200C.c: BpcDef_InitPool. Belongs to lib/libs/middleware_particle_bpc_def.c, kept apart because its declarations differ from its neighbours'. */
/* 801C200C size 0x180 likely: 0x7E0 byte records */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4f.h"

extern BpcNodeDef *sBpcDefFreeList;
extern BpcNodeDef *lbl_803B27E8; /* start of the pool */
extern u32 lbl_803B27EC;         /* number of records in it */
void *memset(void *dst, int value, u32 size);

/* Splits a block of memory into the pool of node definitions and links them into the list of free ones. The
 * start and the count are kept too. Returns BPC_ERR_BUSY when the pool exists already. */
s32 BpcDef_InitPool(BpcNodeDef *pool, u32 size) {
    u32 count = size / sizeof(BpcNodeDef);
    u32 i;

    if (sBpcDefFreeList != NULL) {
        return BPC_ERR_BUSY;
    }
    memset(pool, 0, size);
    sBpcDefFreeList = pool;
    lbl_803B27E8 = pool;
    lbl_803B27EC = count;
    for (i = 1; i < count; i++) {
        sBpcDefFreeList[i - 1].nextFree = &sBpcDefFreeList[i];
    }
    sBpcDefFreeList[i - 1].nextFree = NULL;
    return BPC_OK;
}
