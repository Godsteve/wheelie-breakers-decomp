/* Finds the smallest free block that has at least size bytes, or NULL if there is none. */
MemBlock *MemTree_FindFit(MemBlock **root, s32 size) {
    MemBlock *block = *root;
    MemBlock *best = NULL;

    MemBlock *next;

    while (block != NULL) {
        /* Large enough: remember it and look left for a smaller one. Too small: look right. */
        if ((s32)block->key >= size) {
            best = block;
            next = block->left;
        } else {
            next = block->right;
        }
        block = next;
    }
    return best;
}
