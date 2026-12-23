#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* The class names are defined in the original file; the compiler reaches all three from one base register. */
WB_G3D_DEFINE_TYPE_NAME(sAnmObjChrName, "AnmObjChr");
WB_G3D_DEFINE_TYPE_NAME(sAnmObjChrNodeName, "AnmObjChrNode");
WB_G3D_DEFINE_TYPE_NAME(sAnmObjChrBlendName, "AnmObjChrBlend");

static inline bool AnmObjChr_IsDerivedFrom(const AnmObjChr *self, TypeObj type) {
    return type == TypeObj(sAnmObjChrName) ? true : self->AnmObj::IsDerivedFrom(type);
}

static inline bool AnmObjChrNode_IsDerivedFrom(const AnmObjChrNode *self, TypeObj type) {
    return type == TypeObj(sAnmObjChrNodeName) ? true : AnmObjChr_IsDerivedFrom(self, type);
}

/* Tells whether the object can be used as the given type: AnmObjChrBlend itself or one of its parent classes. */
extern "C" bool nw4r_g3d_AnmObjChrBlend_IsDerivedFrom(const AnmObjChrBlend *self, TypeObj type) {
    if (type == TypeObj(sAnmObjChrBlendName)) {
        return true;
    }
    return AnmObjChrNode_IsDerivedFrom(self, type);
}

#pragma cplusplus reset
