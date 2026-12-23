#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Tells whether the object can be used as the given type: AnmObjMatClrRes itself or one of its parent classes. */
extern "C" bool nw4r_g3d_AnmObjMatClrRes_IsDerivedFrom(const AnmObjMatClrRes *self, TypeObj type) {
    if (type == AnmObjMatClrRes::GetTypeObjStatic()) {
        return true;
    }
    return self->AnmObjMatClr::IsDerivedFrom(type);
}

#pragma cplusplus reset
