#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* The class names are defined in the original file; the compiler reaches all three from one base register. */
WB_G3D_DEFINE_TYPE_NAME(sAnmObjTexSrtName, "AnmObjTexSrt");
WB_G3D_DEFINE_TYPE_NAME(sAnmObjTexSrtNodeName, "AnmObjTexSrtNode");
WB_G3D_DEFINE_TYPE_NAME(sAnmObjTexSrtOverrideName, "AnmObjTexSrtOverride");

static inline bool AnmObjTexSrt_IsDerivedFrom(const AnmObjTexSrt *self, TypeObj type) {
    return type == TypeObj(sAnmObjTexSrtName) ? true : self->AnmObj::IsDerivedFrom(type);
}

static inline bool AnmObjTexSrtNode_IsDerivedFrom(const AnmObjTexSrtNode *self, TypeObj type) {
    return type == TypeObj(sAnmObjTexSrtNodeName) ? true : AnmObjTexSrt_IsDerivedFrom(self, type);
}

/* Tells whether the object can be used as the given type: AnmObjTexSrtOverride itself or one of its parent
 * classes. */
extern "C" bool nw4r_g3d_AnmObjTexSrtOverride_IsDerivedFrom(const AnmObjTexSrtOverride *self, TypeObj type) {
    if (type == TypeObj(sAnmObjTexSrtOverrideName)) {
        return true;
    }
    return AnmObjTexSrtNode_IsDerivedFrom(self, type);
}

#pragma cplusplus reset
