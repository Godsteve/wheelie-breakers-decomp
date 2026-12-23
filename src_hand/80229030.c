#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Destructor of a texture movement animation that plays data from a file. */
extern "C" AnmObjTexSrtRes *nw4r_g3d_AnmObjTexSrtRes_dtor(AnmObjTexSrtRes *self, s16 inCharge) {
    if (self != NULL) {
        AnmObjKind_Destruct(self);
    }
    return self;
}

#pragma cplusplus reset
