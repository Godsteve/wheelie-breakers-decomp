#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 rand(void);
#include "wb/lib_r4f.h"

extern void (*const sBpcDestroyTable[2])(BpcNode *node);

/* Destroys all children of a group with the destroy function of their type. */
void BpcGroup_DestroyChildren(BpcNode *self) {
    BpcNode *child = self->child;
    BpcNode *next;

    while (child != NULL) {
        next = child->next;
        sBpcDestroyTable[child->type](child);
        child = next;
    }
}
