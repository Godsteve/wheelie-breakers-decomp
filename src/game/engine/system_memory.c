/* game/engine/system_memory.c  0x80013294-0x80013514. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"


/* 80013294 size 0x88 proven: sets start, size, id and one free block with magic 0x1E240 */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
void MemTree_Insert(MemBlock **root, MemBlock *block);

static inline void MemBlock_Init(MemBlock *block) {
    block->data = NULL;
    block->self = NULL;
    block->magic = 0x1E240;
    block->state = 0;
    block->size = 0;
    *(u32 *)block->unk20 = 0;
    block->prev = NULL;
    block->next = NULL;
    block->nextPending = NULL;
    *(u32 *)block->unk34 = 0;
    block->name[0] = 0;
    *(u32 *)block->unk78 = 0;
}

/* Sets up a heap over a memory area: it stores the settings and makes one free block that covers the whole
 * area. size is in bytes, align is the alignment used when an allocation asks for none. */
void MemHeap_Init(MemHeap *self, u32 size, void *start, s32 align) {
    MemBlock *block;
    u8 *data;

    self->size = size;
    self->start = start;
    /* unk8 is the running number given to the next allocation. */
    *(u32 *)self->unk8 = 0;
    self->pendingFree = NULL;
    self->defaultAlign = align;
    self->blockCount = 0;
    self->usedBytes = 0;
    /* The first block header lies at the start of the area. */
    block = self->start;
    MemBlock_Init(block);
    data = (u8 *)block + sizeof(MemBlock);
    /* The word before the data always points back to the block header; MemHeap_GetBlock can find the header this way. */
    *(MemBlock **)(data - 4) = block;
    block->data = data;
    block->size = self->size;
    /* The tree of free blocks is sorted by size. */
    block->key = block->size;
    block->parent = NULL;
    block->left = NULL;
    block->right = NULL;
    MemTree_Insert(&self->treeRoot, block);
}
#pragma pop

/* 8001331C size 0x1F8 proven: takes pending blocks and merges free neighbours */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
void MemTree_Remove(MemBlock **root, MemBlock *block);
void MemTree_Insert(MemBlock **root, MemBlock *block);

/* returns the waiting blocks to the tree and joins them with free neighbours */
void MemHeap_ProcessFrees(MemHeap *self) {
    MemBlock *block;
    MemBlock *merged;
    s32 i;

    for (block = self->pendingFree; block != NULL; block = block->nextPending) {
        merged = block;
        block->key = block->size;
        self->blockCount--;
        self->usedBytes -= block->size;
        if (block->next != NULL && block->next->state == 0) {
            MemTree_Remove(&self->treeRoot, block->next);
            block->size += block->next->size;
            block->next = block->next->next;
            if (block->next != NULL) {
                block->next->prev = block;
            }
            block->key = block->size;
        }
        if (block->prev != NULL && block->prev->state == 0) {
            MemTree_Remove(&self->treeRoot, block->prev);
            block->prev->size += block->size;
            block->prev->next = block->next;
            if (block->prev->next != NULL) {
                block->next->prev = block->prev;
            }
            merged = block->prev;
            merged->key = merged->size;
        }
        block->state = 0;
        merged->parent = NULL;
        merged->left = NULL;
        merged->right = NULL;
        MemTree_Insert(&self->treeRoot, merged);
        for (i = 0; i < 0x40; i++) {
            block->name[i] = 0;
        }
        *(s32 *)block->unk78 = 0;
    }
    self->pendingFree = NULL;
}
#pragma pop
