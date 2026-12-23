/* lib/libs/middleware_particle_bpc_emitter__801C2600.c: BpcEmitter_InitPool. Belongs to lib/libs/middleware_particle_bpc_emitter.c, kept apart because its declarations differ from its neighbours'. */
/* 801C2600 size 0x160 likely: 0x40 byte records */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4f.h"

extern BpcGenerator *sBpcEmitterFreeList;
void *memset(void *dst, int value, u32 size);

/* Splits a block of memory into the pool of emitters and links them into the list of free ones. Returns
 * BPC_ERR_BUSY when the pool exists already. */
s32 BpcEmitter_InitPool(BpcGenerator *pool, u32 size) {
    u32 count = size / sizeof(BpcGenerator);
    u32 i;

    if (sBpcEmitterFreeList != NULL) {
        return BPC_ERR_BUSY;
    }
    memset(pool, 0, size);
    sBpcEmitterFreeList = pool;
    for (i = 1; i < count; i++) {
        sBpcEmitterFreeList[i - 1].next = &sBpcEmitterFreeList[i];
    }
    sBpcEmitterFreeList[i - 1].next = NULL;
    return BPC_OK;
}
