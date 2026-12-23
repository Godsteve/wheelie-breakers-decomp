#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* The class names are defined in the original file; the compiler reaches all three from one base register. */
WB_G3D_DEFINE_TYPE_NAME(sAnmObjMatClrName, "AnmObjMatClr");
WB_G3D_DEFINE_TYPE_NAME(sAnmObjMatClrNodeName, "AnmObjMatClrNode");
WB_G3D_DEFINE_TYPE_NAME(sAnmObjMatClrOverrideName, "AnmObjMatClrOverride");

static inline bool AnmObjMatClr_IsDerivedFrom(const AnmObjMatClr *self, TypeObj type) {
    return type == TypeObj(sAnmObjMatClrName) ? true : self->AnmObj::IsDerivedFrom(type);
}

static inline bool AnmObjMatClrNode_IsDerivedFrom(const AnmObjMatClrNode *self, TypeObj type) {
    return type == TypeObj(sAnmObjMatClrNodeName) ? true : AnmObjMatClr_IsDerivedFrom(self, type);
}

/* Tells whether the object can be used as the given type: AnmObjMatClrOverride itself or one of its parent
 * classes. */
extern "C" bool nw4r_g3d_AnmObjMatClrOverride_IsDerivedFrom(const AnmObjMatClrOverride *self, TypeObj type) {
    if (type == TypeObj(sAnmObjMatClrOverrideName)) {
        return true;
    }
    return AnmObjMatClrNode_IsDerivedFrom(self, type);
}

#pragma cplusplus reset
