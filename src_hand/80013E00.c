MemBlock *MemTree_InsertFixup(MemBlock *block);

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
