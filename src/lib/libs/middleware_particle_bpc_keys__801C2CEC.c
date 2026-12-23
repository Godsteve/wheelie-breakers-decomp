/* lib/libs/middleware_particle_bpc_keys__801C2CEC.c: BpcKeyBlock_Alloc. Belongs to lib/libs/middleware_particle_bpc_keys.c, kept apart because its declarations differ from its neighbours'. */
/* 801C2CEC size 0xDC likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4f.h"

extern BpcKey *sBpcKeyBlockFreeList;
extern s32 sBpcKeyBlockUsedCount;
void *memset(void *dst, int value, u32 size);

/* takes a run of neighbouring blocks, so that they can be used as an array */
s32 BpcKeyBlock_Alloc(BpcKey **out, u32 count) {
    BpcKey *first;
    u32 found;
    BpcKey *before;
    BpcKey *block;
    BpcKey *last;

    before = NULL;
    last = NULL;
    found = 0;
    first = sBpcKeyBlockFreeList;
    block = first;

    while (found < count) {
        if (block == NULL) {
            return BPC_ERR_BUSY;
        }
        if (found != 0 && (u32) block - (u32) last >= 2 * sizeof(BpcKey)) {
            first = block;
            before = last;
            found = 0;
        }
        last = block;
        block = block->next;
        found++;
    }
    if (before == NULL) {
        sBpcKeyBlockFreeList = block;
    } else {
        before->next = block;
    }
    last->next = NULL;
    *out = first;
    while (first != NULL) {
        memset(first, 0, 0x14);
        first = first->next;
    }
    sBpcKeyBlockUsedCount += count;
    return BPC_OK;
}
