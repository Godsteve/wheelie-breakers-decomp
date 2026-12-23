#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Destructor of a bone animation. */
extern "C" AnmObjChr *nw4r_g3d_AnmObjChr_dtor(AnmObjChr *self, s16 inCharge) {
    if (self != NULL) {
        AnmObj_Destruct(self);
    }
    return self;
}

#pragma cplusplus reset
