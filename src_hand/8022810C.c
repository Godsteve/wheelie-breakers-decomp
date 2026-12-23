#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Sets all children to the given frame. */
extern "C" void nw4r_g3d_AnmObjTexSrtNode_SetFrame(AnmObjTexSrtNode *self, f32 frame) {
    for (int i = 0; i < self->numChildren; i++) {
        if (self->children[i] != NULL) {
            self->children[i]->SetFrame(frame);
        }
    }
}

#pragma cplusplus reset
