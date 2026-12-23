#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Destructor of a texture change animation that plays data from a file. */
extern "C" AnmObjTexPatRes *__dt__Q34nw4r3g3d15AnmObjTexPatResFv(AnmObjTexPatRes *self, s16 inCharge) {
    if (self != NULL) {
        AnmObjKind_Destruct(self);
    }
    return self;
}

#pragma cplusplus reset
