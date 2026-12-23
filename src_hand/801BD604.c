#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 rand(void);
#include "wb/lib_r4f.h"

/* Puts a node definition at the end of the child list of self and sets its parent. */
void BpcDef_AppendChild(BpcNodeDef *self, BpcNodeDef *child) {
    BpcNodeDef *last;

    child->parent = self;
    last = self->child;
    if (last != NULL) {
        while (last->next != NULL) {
            last = last->next;
        }
        last->next = child;
    } else {
        self->child = child;
    }
}
