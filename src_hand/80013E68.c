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
