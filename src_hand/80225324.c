#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Moves all children on to their next frame. */
extern "C" void nw4r_g3d_AnmObjMatClrNode_UpdateFrame(AnmObjMatClrNode *self) {
    for (int i = 0; i < self->numChildren; i++) {
        if (self->children[i] != NULL) {
            self->children[i]->UpdateFrame();
        }
    }
}

#pragma cplusplus reset
