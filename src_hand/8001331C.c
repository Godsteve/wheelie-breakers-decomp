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
