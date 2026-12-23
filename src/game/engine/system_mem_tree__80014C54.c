/* game/engine/system_mem_tree__80014C54.c: MemTree_Remove. Belongs to game/engine/system_mem_tree.c, kept apart because its declarations differ from its neighbours'. */
/* 80014C54 size 0x224 proven: removes a given block */
#include "wb/engine.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
MemBlock *MemTree_RemoveNode(MemBlock *block);
void MemTree_Check(MemBlock *block);

/* the original built the recursion of MemTree_Check into itself */
static inline void MemTree_Check1(MemBlock *block) {
    if (block->left != NULL) {
        MemTree_Check(block->left);
    }
    if (block->right != NULL) {
        MemTree_Check(block->right);
    }
}

static inline void MemTree_Check2(MemBlock *block) {
    if (block->left != NULL) {
        MemTree_Check1(block->left);
    }
    if (block->right != NULL) {
        MemTree_Check1(block->right);
    }
}

static inline void MemTree_Check3(MemBlock *block) {
    if (block->left != NULL) {
        MemTree_Check2(block->left);
    }
    if (block->right != NULL) {
        MemTree_Check2(block->right);
    }
}

static inline void MemTree_Check4(MemBlock *block) {
    if (block->left != NULL) {
        MemTree_Check3(block->left);
    }
    if (block->right != NULL) {
        MemTree_Check3(block->right);
    }
}

/* Takes a block out of the tree of free blocks and updates *root. */
void MemTree_Remove(MemBlock **root, MemBlock *block) {
    MemBlock *newRoot = MemTree_RemoveNode(block);

    if (newRoot != NULL) {
        *root = newRoot;
    /* No new root and the block was the root: the tree is now empty. */
    } else if (block == *root) {
        *root = NULL;
    }
    if (*root != NULL) {
        MemTree_Check4(*root);
    }
}
