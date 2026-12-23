#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4f.h"

extern BpcKey *sBpcKeyBlockFreeList;
extern s32 sBpcKeyBlockUsedCount;

/* puts a chain back; the free list stays sorted by address */
void BpcKeyBlock_Free(BpcKey *blocks) {
    BpcKey *block;
    BpcKey *last = blocks;
    BpcKey *before = NULL;

    while (last->next != NULL) {
        last = last->next;
    }
    block = sBpcKeyBlockFreeList;
    while (block < blocks) {
        if (block == NULL) {
            break;
        }
        before = block;
        block = block->next;
        sBpcKeyBlockUsedCount--;
    }
    last->next = block;
    if (before == NULL) {
        sBpcKeyBlockFreeList = blocks;
    } else {
        before->next = blocks;
    }
}
