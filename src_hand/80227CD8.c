#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the type of this object, AnmObjTexPatNode. Used to check types while the program runs. */
extern "C" TypeObj nw4r_g3d_AnmObjTexPatNode_GetTypeObj(const AnmObjTexPatNode *self) {
    return AnmObjTexPatNode::GetTypeObjStatic();
}

#pragma cplusplus reset
