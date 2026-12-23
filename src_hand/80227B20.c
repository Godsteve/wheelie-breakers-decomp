#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* The class names are defined in the original file; the compiler reaches all three from one base register. */
WB_G3D_DEFINE_TYPE_NAME(sAnmObjTexPatName, "AnmObjTexPat");
WB_G3D_DEFINE_TYPE_NAME(sAnmObjTexPatNodeName, "AnmObjTexPatNode");
WB_G3D_DEFINE_TYPE_NAME(sAnmObjTexPatOverrideName, "AnmObjTexPatOverride");

static inline bool AnmObjTexPat_IsDerivedFrom(const AnmObjTexPat *self, TypeObj type) {
    return type == TypeObj(sAnmObjTexPatName) ? true : self->AnmObj::IsDerivedFrom(type);
}

static inline bool AnmObjTexPatNode_IsDerivedFrom(const AnmObjTexPatNode *self, TypeObj type) {
    return type == TypeObj(sAnmObjTexPatNodeName) ? true : AnmObjTexPat_IsDerivedFrom(self, type);
}

/* Tells whether the object can be used as the given type: AnmObjTexPatOverride itself or one of its parent
 * classes. */
extern "C" bool IsDerivedFrom__Q34nw4r3g3d20AnmObjTexPatOverrideCFQ44nw4r3g3d6G3dObj7TypeObj(const AnmObjTexPatOverride *self, TypeObj type) {
    if (type == TypeObj(sAnmObjTexPatOverrideName)) {
        return true;
    }
    return AnmObjTexPatNode_IsDerivedFrom(self, type);
}

#pragma cplusplus reset
