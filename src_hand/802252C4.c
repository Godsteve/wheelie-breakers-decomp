#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Removes all children. */
extern "C" void nw4r_g3d_AnmObjMatClrOverride_DetachAll(AnmObjMatClrNode *self) {
    for (int i = 0; i < self->numChildren; i++) {
        self->Detach(i);
    }
}

#pragma cplusplus reset
