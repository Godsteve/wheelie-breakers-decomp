#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* This class has no children to mix, so the weight is always 0. */
extern "C" f32 nw4r_g3d_AnmObjShp_GetWeight(const AnmObjShp *self, int index) {
    return 0.0f;
}

#pragma cplusplus reset
