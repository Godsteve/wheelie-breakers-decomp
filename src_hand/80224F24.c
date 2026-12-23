#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the type of this object, AnmObjVisRes. Used to check types while the program runs. */
extern "C" TypeObj GetTypeObj__Q34nw4r3g3d12AnmObjVisResCFv(const AnmObjVisRes *self) {
    return AnmObjVisRes::GetTypeObjStatic();
}

#pragma cplusplus reset
