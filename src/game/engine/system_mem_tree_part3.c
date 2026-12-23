/* game/engine/system_mem_tree_part3.c  0x80014E78-0x80014EB0. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

MemBlock *MemTree_FindFit(MemBlock **root, s32 size);

/* 80014E78 size 0x38 proven: finds smallest free block of at least the size */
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
