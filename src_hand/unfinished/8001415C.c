#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
/* color: 0 red, 1 black */

/* Turns the tree to the left at node: its right child takes its place and node becomes the left child. */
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

/* The same to the right: the left child takes the place of node. */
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

/* Repairs the red-black tree of the free memory blocks after node was added as a red block. A red block must
 * not have a red parent. Returns the new root when it changed, otherwise NULL.
 * Not finished: the original reads parent->parent and parent->left twice, here the compiler joins these reads
 * and the function is 12 bytes too short. */
MemBlock *MemTree_InsertFixup(MemBlock *node) {
    MemBlock *parent;
    MemBlock *newRoot = NULL;

    parent = node->parent;

    /* The root is always black. */
    if (parent == NULL) {
        node->color = 1;
        return node;
    }
    /* With a black parent nothing is wrong. Two red blocks in a row must be repaired. */
    if (parent->color == 0) {
        MemBlock *uncle = NULL;
        MemBlock *grand = NULL;
        s32 parentIsLeft = 0;
        s32 nodeIsLeft;

        /* Find the grandparent and the uncle, the other child of the grandparent. */
        if (parent->parent != NULL) {
            grand = parent->parent;
            uncle = grand->left;
            if (uncle == parent) {
                uncle = grand->right;
                parentIsLeft = 1;
            }
        }
        /* Red uncle: colouring is enough. The grandparent is red now, so go on from there. */
        if (uncle != NULL && uncle->color == 0) {
            uncle->color = 1;
            node->parent->color = 1;
            grand->color = 0;
            newRoot = MemTree_InsertFixup(grand);
        } else {
            /* Black or missing uncle: the tree must be turned. */
            nodeIsLeft = 0;
            if (parent->left == node) {
                nodeIsLeft = 1;
            }
            if (parentIsLeft) {
                /* Node on the inner side: bring it to the outer side first and repair again from the old parent. */
                if (!nodeIsLeft) {
                    MemTree_RotateLeft(parent);
                    newRoot = MemTree_InsertFixup(parent);
                } else {
                    /* Node on the outer side: the parent takes the place of the grandparent. */
                    if (grand->parent == NULL) {
                        newRoot = parent;
                    }
                    parent->color = 1;
                    grand->color = 0;
                    MemTree_RotateRight(grand);
                }
            } else {
                /* The same, mirrored. */
                if (nodeIsLeft) {
                    MemTree_RotateRight(parent);
                    newRoot = MemTree_InsertFixup(parent);
                } else {
                    if (grand->parent == NULL) {
                        newRoot = parent;
                    }
                    parent->color = 1;
                    grand->color = 0;
                    MemTree_RotateLeft(grand);
                }
            }
        }
    }
    return newRoot;
}
