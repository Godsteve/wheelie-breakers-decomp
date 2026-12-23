#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Tells whether the object can be used as the given type: ScnGroup itself or one of its parent classes. */
extern "C" bool IsDerivedFrom__Q34nw4r3g3d8ScnGroupCFQ44nw4r3g3d6G3dObj7TypeObj(const ScnGroup *self, TypeObj type) {
    if (type == ScnGroup::GetTypeObjStatic()) {
        return true;
    }
    return self->ScnObj::IsDerivedFrom(type);
}

#pragma cplusplus reset
