#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Handles messages from the scene: a child was removed elsewhere, or the parent of this object has changed.
 * info is the child or the new parent. */
extern "C" void nw4r_g3d_AnmObjTexSrtNode_G3dProc(AnmObjTexSrtNode *self, u32 task, u32 param, void *info) {
    switch (task) {
    /* find the child and remove it here as well */
    case G3DPROC_CHILD_DETACHED:
        for (int i = 0; i < self->numChildren; i++) {
            if (self->children[i] == info) {
                self->Detach(i);
                return;
            }
        }
        break;
    case G3DPROC_DETACH_PARENT:
        self->parent = NULL;
        break;
    case G3DPROC_ATTACH_PARENT:
        self->parent = (G3dObj *)info;
        break;
    }
}

#pragma cplusplus reset
