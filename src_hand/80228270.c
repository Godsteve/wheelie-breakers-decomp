#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the speed of the first child, or 1 without children. */
extern "C" f32 nw4r_g3d_AnmObjTexSrtNode_GetUpdateRate(const AnmObjTexSrtNode *self) {
    for (int i = 0; i < self->numChildren; i++) {
        if (self->children[i] != NULL) {
            return self->children[i]->GetUpdateRate();
        }
    }
    return 1.0f;
}

#pragma cplusplus reset
