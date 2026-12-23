#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the name of the class AnmObjChrNode as text. */
extern "C" const char *nw4r_g3d_AnmObjChrNode_GetTypeName(const AnmObjChrNode *self) {
    return self->GetTypeObj().GetTypeName();
}

#pragma cplusplus reset
