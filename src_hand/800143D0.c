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
