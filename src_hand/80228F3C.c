#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Run-time type check: is this object of the given class, or of a class derived from it? The class names
 * are compared one after the other, from the object's own class up to the common base class. */
extern "C" bool IsDerivedFrom__Q34nw4r3g3d15AnmObjTexSrtResCFQ44nw4r3g3d6G3dObj7TypeObj(const AnmObjTexSrtRes *self, TypeObj type) {
    if (type == AnmObjTexSrtRes::GetTypeObjStatic()) {
        return true;
    }
    return self->AnmObjTexSrt::IsDerivedFrom(type);
}

#pragma cplusplus reset
