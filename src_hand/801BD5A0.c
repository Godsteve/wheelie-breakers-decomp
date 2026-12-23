#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 rand(void);
#include "wb/lib_r4f.h"

/* Takes a node out of the child list of its parent. The node must have a parent. Other children keep their
 * order. */
void BpcNode_UnlinkChild(BpcNode *self) {
    BpcNode *parent = self->parent;
    BpcNode *previous = parent->child;
    BpcNode *node;

    /* not the first child: look for the one in front of it */
    if (previous != self) {
        node = previous->next;
        while (node != NULL) {
            if (node == self) {
                previous->next = node->next;
                self->next = NULL;
                self->parent = NULL;
                return;
            }
            previous = node;
            node = node->next;
        }
        return;
    }
    /* it was the first child */
    parent->child = self->next;
    self->next = NULL;
    self->parent = NULL;
}
