#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
/* color: 0 red, 1 black */
static inline void MemTree_RotateLeft(MemBlock *node) {
    MemBlock *moved;
    MemBlock *parent = node->parent;
    MemBlock *child = node->right;

    node->right = child->left;
    node->parent = child;
    child->left = node;
    child->parent = parent;
    moved = node->right;
    if (moved != NULL) {
        moved->parent = node;
    }
    if (parent != NULL) {
        if (parent->left == node) {
            parent->left = child;
        } else {
            parent->right = child;
        }
    }
}

static inline void MemTree_RotateRight(MemBlock *node) {
    MemBlock *moved;
    MemBlock *parent = node->parent;
    MemBlock *child = node->left;

    node->left = child->right;
    node->parent = child;
    child->right = node;
    child->parent = parent;
    moved = node->left;
    if (moved != NULL) {
        moved->parent = node;
    }
    if (parent != NULL) {
        if (parent->left == node) {
            parent->left = child;
        } else {
            parent->right = child;
        }
    }
}

static inline s8 MemTree_IsRed(MemBlock *node) {
    return node->color == 0;
}

static inline s32 MemTree_IsBlack(MemBlock *node) {
    s32 black = 1;

    if (node != NULL && node->color == 0) {
        black = 0;
    }
    return black;
}

/* returns the new root when it changed */
MemBlock *MemTree_RemoveFixup(MemBlock *node) {
    MemBlock *parent = node->parent;
    MemBlock *newRoot = NULL;
    MemBlock *sibling;
    MemBlock *right;
    MemBlock *left;
    s32 rightBlack;
    s32 nodeIsLeft;
    s32 leftBlack;
    u8 color;
    MemBlock *next;

    if (parent != NULL) {
        nodeIsLeft = 0;
        sibling = parent->left;
        if (sibling == node) {
            sibling = parent->right;
            nodeIsLeft = 1;
        }
        if (sibling != NULL) {
            left = sibling->left;
            right = sibling->right;
            rightBlack = MemTree_IsBlack(right);
            leftBlack = MemTree_IsBlack(left);
            if (sibling->color == 0) {
                sibling->color = 1;
                parent->color = MemTree_IsRed(parent);
                if (parent->parent == NULL) {
                    newRoot = sibling;
                }
                if (nodeIsLeft) {
                    MemTree_RotateLeft(parent);
                    next = left;
                } else {
                    next = right;
                    MemTree_RotateRight(parent);
                }
                sibling = next;
                left = sibling->left;
                right = sibling->right;
                rightBlack = MemTree_IsBlack(right);
                leftBlack = MemTree_IsBlack(left);
            }
            if (sibling->color == 1) {
                if (rightBlack && leftBlack) {
                    if (node->parent->color != 0) {
                        sibling->color = 0;
                        newRoot = MemTree_RemoveFixup(node->parent);
                    } else {
                        node->parent->color = 1;
                        sibling->color = 0;
                    }
                } else if (nodeIsLeft) {
                    if (rightBlack) {
                        sibling->color = 0;
                        left->color = 1;
                        MemTree_RotateRight(sibling);
                        right = sibling;
                        sibling = left;
                    }
                    color = node->parent->color;
                    node->parent->color = sibling->color;
                    sibling->color = color;
                    right->color = 1;
                    if (node->parent->parent == NULL) {
                        newRoot = sibling;
                    }
                    MemTree_RotateLeft(node->parent);
                } else {
                    if (leftBlack) {
                        sibling->color = 0;
                        right->color = 1;
                        MemTree_RotateLeft(sibling);
                        left = sibling;
                        sibling = right;
                    }
                    color = node->parent->color;
                    node->parent->color = sibling->color;
                    sibling->color = color;
                    left->color = 1;
                    if (node->parent->parent == NULL) {
                        newRoot = sibling;
                    }
                    MemTree_RotateRight(node->parent);
                }
            }
        }
    }
    return newRoot;
}
