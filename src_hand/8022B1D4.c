#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* only blending nodes have weights */
extern "C" void nw4r_g3d_AnmObjShp_SetWeight(AnmObjShp *self, int index, f32 weight) {
}

#pragma cplusplus reset
