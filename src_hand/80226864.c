#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* only the node classes have children */
extern "C" AnmObjTexPatRes *nw4r_g3d_AnmObjTexPat_Attach(AnmObjTexPat *self, int index, AnmObjTexPatRes *res) {
    return NULL;
}

#pragma cplusplus reset
