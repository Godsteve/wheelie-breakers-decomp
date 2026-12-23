#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

extern "C" void *__dt__Q34nw4r3g3d8ScnGroupFv(ScnGroup *self, s16 inCharge);

/* Destructor of a group that shows one of several models depending on the level of detail. */
extern "C" ScnLOD *nw4r_g3d_ScnLOD_dtor(ScnLOD *self, s16 inCharge) {
    if (self != NULL) {
        __dt__Q34nw4r3g3d8ScnGroupFv(self, 0);
    }
    return self;
}

#pragma cplusplus reset
