#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Sets the speed of all children: the number of frames they move on per update. */
extern "C" void nw4r_g3d_AnmObjTexSrtNode_SetUpdateRate(AnmObjTexSrtNode *self, f32 rate) {
    for (int i = 0; i < self->numChildren; i++) {
        if (self->children[i] != NULL) {
            self->children[i]->SetUpdateRate(rate);
        }
    }
}

#pragma cplusplus reset
