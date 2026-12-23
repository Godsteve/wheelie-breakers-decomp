#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Separates the shape change animation from its model. All links to the animation data are removed. */
extern "C" void nw4r_g3d_AnmObjShp_Release(AnmObjShp *self) {
    for (int i = 0; i < self->numBinding; i++) {
        self->binding[i] = BINDING_UNDEFINED;
    }
    self->SetAnmFlag(AnmObj::FLAG_ANM_BOUND, false);
}

#pragma cplusplus reset
