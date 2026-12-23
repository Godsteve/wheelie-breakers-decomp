#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Tells whether the object can be used as the given type: ScnObj itself or one of its parent classes. */
extern "C" bool IsDerivedFrom__Q34nw4r3g3d6ScnObjCFQ44nw4r3g3d6G3dObj7TypeObj(const ScnObj *self, TypeObj type) {
    if (type == ScnObj::GetTypeObjStatic()) {
        return true;
    }
    return self->G3dObj::IsDerivedFrom(type);
}

#pragma cplusplus reset
