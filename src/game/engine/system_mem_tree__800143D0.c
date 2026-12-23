/* game/engine/system_mem_tree__800143D0.c: MemTree_FindEnd. Belongs to game/engine/system_mem_tree.c, kept apart because its declarations differ from its neighbours'. */
/* 800143D0 size 0x58 tested: walks down one side of the tree | live: on the same tree returned the block with key 90, the rightmost */
#include "wb/engine.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
/* the rightmost block below root; the compiler built the recursion into itself */
MemBlock *MemTree_FindEnd(MemBlock *block);

static inline MemBlock *MemTree_FindEnd1(MemBlock *block) {
    if (block->right != NULL) {
        return MemTree_FindEnd(block->right);
    }
    return block;
}

static inline MemBlock *MemTree_FindEnd2(MemBlock *block) {
    if (block->right != NULL) {
        return MemTree_FindEnd1(block->right);
    }
    return block;
}

static inline MemBlock *MemTree_FindEnd3(MemBlock *block) {
    if (block->right != NULL) {
        return MemTree_FindEnd2(block->right);
    }
    return block;
}

static inline MemBlock *MemTree_FindEnd4(MemBlock *block) {
    if (block->right != NULL) {
        return MemTree_FindEnd3(block->right);
    }
    return block;
}

/* Returns the rightmost block below this one, which is the block with the largest key. */
MemBlock *MemTree_FindEnd(MemBlock *block) {
    if (block->right != NULL) {
        return MemTree_FindEnd4(block->right);
    }
    return block;
}
