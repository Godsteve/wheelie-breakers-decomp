#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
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

/* Walks through the whole tree below block. Only the walk is left; nothing is tested here. */
void MemTree_Check(MemBlock *block) {
    if (block->left != NULL) {
        MemTree_Check3(block->left);
    }
    if (block->right != NULL) {
        MemTree_Check3(block->right);
    }
}
