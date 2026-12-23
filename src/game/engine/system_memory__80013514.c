/* game/engine/system_memory__80013514.c: MemHeap_Alloc. Belongs to game/engine/system_memory.c, kept apart because its declarations differ from its neighbours'. */
/* 80013514 size 0x1A4 proven: best-fit lookup, splits block, marks it used */
#include "wb/engine.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
MemBlock *MemTree_FindFit(MemBlock **root, u32 size);
void MemTree_Remove(MemBlock **root, MemBlock *block);
void MemTree_Insert(MemBlock **root, MemBlock *block);
void *memset(void *dst, int value, u32 size);

static inline void MemBlock_Init(MemBlock *block) {
    block->magic = 0x1E240;
    block->state = 0;
    block->size = 0;
    *(u32 *)block->unk20 = 0;
    block->data = NULL;
    block->prev = NULL;
    block->next = NULL;
    block->nextPending = NULL;
    *(u32 *)block->unk34 = 0;
    block->name[0] = 0;
    *(u32 *)block->unk78 = 0;
    block->self = NULL;
}

static inline MemBlock *MemHeap_TakeFit(MemHeap *self, u32 size) {
    MemBlock *found = NULL;
    MemBlock *block = MemTree_FindFit(&self->treeRoot, size);

    if (block != NULL) {
        found = block;
        MemTree_Remove(&self->treeRoot, block);
    }
    return found;
}

/* Allocates size bytes from the heap. align 0 means the default alignment. Returns NULL when no free block is
 * large enough. */
void *MemHeap_Alloc(MemHeap *self, u32 size, u32 align) {
    MemBlock *block;
    MemBlock *rest;
    u32 dataOffset;
    u32 usedSize;

    if (align == 0) {
        align = self->defaultAlign;
    }
    /* Round the size up to a multiple of 16. */
    size = (size + 15) & ~15;
    /* Ask for some extra room for the header and for the alignment. */
    block = MemHeap_TakeFit(self, size + align * 2 + sizeof(MemBlock));
    if (block == NULL) {
        return NULL;
    }
    /* Distance from the header to an aligned data address behind it (at least one byte is left between them); the pointer back to the header is stored just before the data. */
    dataOffset = align - (u32)(block + 1) % align + sizeof(MemBlock);
    block->data = (u8 *)block + dataOffset;
    ((MemBlock **)block->data)[-1] = block;
    usedSize = dataOffset + size;
    /* New memory is filled with 0x4C, not with zero. */
    memset(block->data, 0x4C, size);
    block->name[0] = 0;
    *(u32 *)block->unk78 = 0;
    /* If enough is left over, split the block and put the rest back into the tree of free blocks. */
    if (block->size > usedSize + align * 2 + sizeof(MemBlock)) {
        rest = (MemBlock *)((u8 *)block + usedSize);
        MemBlock_Init(rest);
        rest->prev = block;
        rest->next = block->next;
        if (block->next != NULL) {
            block->next->prev = rest;
        }
        block->next = rest;
        rest->size = block->size - usedSize;
        block->size = usedSize;
        *(u32 *)block->unk20 = align;
        rest->key = rest->size;
        rest->parent = NULL;
        rest->left = NULL;
        rest->right = NULL;
        MemTree_Insert(&self->treeRoot, rest);
    }
    /* State 1 = in use. unk34 gets the running number of this allocation. */
    block->state = 1;
    *(s32 *)block->unk34 = (*(s32 *)self->unk8)++;
    block->heapId = self->heapId;
    self->blockCount++;
    self->usedBytes += block->size;
    return block->data;
}
