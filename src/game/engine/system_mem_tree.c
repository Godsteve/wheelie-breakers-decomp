/* game/engine/system_mem_tree.c  0x80013E00-0x800143D0. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

MemBlock *MemTree_InsertFixup(MemBlock *block);
MemBlock *MemTree_InsertNode(MemBlock *node, MemBlock *block);

/* 80013E00 size 0x68 tested: plain ordered insert before the colour fix-up | live: called with six own blocks (keys 50 20 80 60 90 10): a correct red-black search tree came out */
/* Adds block to the size-sorted tree below node: smaller sizes go left, equal or larger ones right. Returns the
 * result of the rebalancing step, which is the new root if the root changed and otherwise NULL. */
MemBlock *MemTree_InsertNode(MemBlock *node, MemBlock *block) {
    if ((s32)block->key < (s32)node->key) {
        if (node->left != NULL) {
            return MemTree_InsertNode(node->left, block);
        } else {
            node->left = block;
            block->parent = node;
            /* New nodes start with colour 0 (red); 1 is black. */
            block->color = 0;
            return MemTree_InsertFixup(block);
        }
    } else {
        if (node->right != NULL) {
            return MemTree_InsertNode(node->right, block);
        } else {
            node->right = block;
            block->parent = node;
            block->color = 0;
            return MemTree_InsertFixup(block);
        }
    }
}

/* 80013E68 size 0x2F4 proven: tree node removal with fix-up call */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
/* color: 0 red, 1 black */
MemBlock *MemTree_RemoveFixup(MemBlock *node);
MemBlock *MemTree_FindEnd(MemBlock *block);

/* the original built four turns of the recursion of MemTree_FindEnd into this function */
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

static inline MemBlock *MemTree_FixRemoved(MemBlock *node) {
    if (node->color == 0) {
        return NULL;
    }
    if (node->color == 0) {
        node->color = 1;
        return NULL;
    }
    return MemTree_RemoveFixup(node);
}

/* takes node out of the tree; returns the new root when it changed */
MemBlock *MemTree_RemoveNode(MemBlock *node) {
    MemBlock *newRoot = NULL;
    MemBlock *other = node->left;
    MemBlock *old;
    MemBlock *result;
    u8 color;

    if (other == NULL && node->right == NULL) {
        if (node->parent != NULL) {
            newRoot = MemTree_FixRemoved(node);
            if (node->parent->left == node) {
                node->parent->left = NULL;
            } else {
                node->parent->right = NULL;
            }
        }
        node->parent = NULL;
        return newRoot;
    }
    if (other != NULL && node->right != NULL) {
        if (other->right != NULL) {
            other = MemTree_FindEnd4(other->right);
        }
        if (node->parent == NULL) {
            newRoot = other;
        }
        old = other->parent;
        other->parent = node->parent;
        if (other->parent != NULL) {
            if (other->parent->left == node) {
                other->parent->left = other;
            } else {
                other->parent->right = other;
            }
        }
        node->parent = old;
        if (node->parent != NULL) {
            if (node->parent == node) {
                node->parent = other;
            } else if (node->parent->left == other) {
                node->parent->left = node;
            } else {
                node->parent->right = node;
            }
        }
        old = other->right;
        other->right = node->right;
        if (other->right != NULL) {
            other->right->parent = other;
        }
        node->right = old;
        if (node->right != NULL) {
            node->right->parent = node;
        }
        old = other->left;
        other->left = node->left;
        if (other->left != NULL) {
            if (other->left == other) {
                other->left = node;
            } else {
                other->left->parent = other;
            }
        }
        node->left = old;
        if (node->left != NULL) {
            node->left->parent = node;
        }
        color = other->color;
        other->color = node->color;
        node->color = color;
        result = MemTree_RemoveNode(node);
        if (result != NULL) {
            newRoot = result;
        }
    } else {
        if (other == NULL) {
            other = node->right;
        }
        if (node->parent != NULL) {
            if (node->parent->left == node) {
                node->parent->left = other;
                other->parent = node->parent;
            } else {
                node->parent->right = other;
                other->parent = node->parent;
            }
        } else {
            other->parent = NULL;
            newRoot = other;
            other->color = 1;
        }
        if (node->color != 0 && other->color != 0) {
            result = MemTree_FixRemoved(node);
            if (result != NULL) {
                newRoot = result;
            }
        } else if (node->color != 0 && other->color == 0) {
            other->color = 1;
        }
    }
    node->parent = NULL;
    node->left = NULL;
    node->right = NULL;
    return newRoot;
}
#pragma pop

/* 8001415C size 0x274 proven: red-black insert rotations and recolouring */
#if 0 /* draft, nearly the same, see docs/PATTERNS.md */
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
#endif
