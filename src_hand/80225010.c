#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* This class has no children, so nothing is removed and NULL is returned. Classes with children replace this
 * function. */
extern "C" AnmObjMatClrRes *nw4r_g3d_AnmObjMatClr_Detach(AnmObjMatClr *self, int index) {
    return NULL;
}

#pragma cplusplus reset
