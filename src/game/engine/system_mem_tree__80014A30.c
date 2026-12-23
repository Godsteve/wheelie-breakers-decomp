/* game/engine/system_mem_tree__80014A30.c: MemTree_Insert. Belongs to game/engine/system_mem_tree.c, kept apart because its declarations differ from its neighbours'. */
/* 80014A30 size 0x224 proven: insert by size plus fix-up */
#include "wb/engine.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
MemBlock *MemTree_InsertNode(MemBlock *root, MemBlock *block);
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

/* Adds a free block to the tree and updates *root if rebalancing gave the tree a new root. */
void MemTree_Insert(MemBlock **root, MemBlock *block) {
    MemBlock *newRoot;

    if (*root == NULL) {
        /* The first block becomes the root, and a root is always black (1). */
        *root = block;
        block->color = 1;
    } else {
        newRoot = MemTree_InsertNode(*root, block);
        if (newRoot != NULL) {
            *root = newRoot;
        }
    }
    if (*root != NULL) {
        /* Walk the tree once; probably a leftover debug check. */
        MemTree_Check4(*root);
    }
}
