/* lib/libs/nw4r_g3d_g3d_anmtexsrt_2_part2.c  0x80228F3C-0x80229274. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 80228F3C size 0x68 proven: type string AnmObjTexSrtRes, vtable 802A3D28 slot order */
#pragma push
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
#pragma pop

/* 80228FA4 size 0x50 proven: type string AnmObjTexSrt, base-class vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Tells whether the object can be used as the given type: AnmObjTexSrt itself or one of its parent classes. */
extern "C" bool nw4r_g3d_AnmObjTexSrt_IsDerivedFrom(const AnmObjTexSrt *self, TypeObj type) {
    if (type == AnmObjTexSrt::GetTypeObjStatic()) {
        return true;
    }
    return self->AnmObj::IsDerivedFrom(type);
}

#pragma cplusplus reset
#pragma pop

/* 80228FF4 size 0x30 proven: type string AnmObjTexSrtRes, vtable 802A3D28 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the name of the class AnmObjTexSrtRes as text. */
extern "C" const char *nw4r_g3d_AnmObjTexSrtRes_GetTypeName(const AnmObjTexSrtRes *self) {
    return self->GetTypeObj().GetTypeName();
}

#pragma cplusplus reset
#pragma pop

/* 80229024 size 0xC proven: type string AnmObjTexSrtRes, vtable 802A3D28 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the type of this object, AnmObjTexSrtRes. Used to check types while the program runs. */
extern "C" TypeObj nw4r_g3d_AnmObjTexSrtRes_GetTypeObj(const AnmObjTexSrtRes *self) {
    return AnmObjTexSrtRes::GetTypeObjStatic();
}

#pragma cplusplus reset
#pragma pop

/* 80229030 size 0x44 proven: type string AnmObjTexSrtRes, vtable 802A3D28 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Destructor of a texture movement animation that plays data from a file. */
extern "C" AnmObjTexSrtRes *nw4r_g3d_AnmObjTexSrtRes_dtor(AnmObjTexSrtRes *self, s16 inCharge) {
    if (self != NULL) {
        AnmObjKind_Destruct(self);
    }
    return self;
}

#pragma cplusplus reset
#pragma pop

/* 80229074 size 0x7C proven: type string AnmObjTexSrtOverride, vtable 802A3D70 slot order */
#pragma push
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
#pragma pop

/* 802290F0 size 0x68 proven: type string AnmObjTexSrtNode, vtable 802A3DB8 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Tells whether the object can be used as the given type: AnmObjTexSrtNode itself or one of its parent classes. */
extern "C" bool nw4r_g3d_AnmObjTexSrtNode_IsDerivedFrom(const AnmObjTexSrtNode *self, TypeObj type) {
    if (type == AnmObjTexSrtNode::GetTypeObjStatic()) {
        return true;
    }
    return self->AnmObjTexSrt::IsDerivedFrom(type);
}

#pragma cplusplus reset
#pragma pop

/* 80229158 size 0x30 proven: type string AnmObjTexSrtOverride, vtable 802A3D70 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the name of the class AnmObjTexSrtOverride as text. */
extern "C" const char *nw4r_g3d_AnmObjTexSrtOverride_GetTypeName(const AnmObjTexSrtOverride *self) {
    return self->GetTypeObj().GetTypeName();
}

#pragma cplusplus reset
#pragma pop

/* 80229188 size 0xC proven: type string AnmObjTexSrtOverride, vtable 802A3D70 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the type of this object, AnmObjTexSrtOverride. Used to check types while the program runs. */
extern "C" TypeObj nw4r_g3d_AnmObjTexSrtOverride_GetTypeObj(const AnmObjTexSrtOverride *self) {
    return AnmObjTexSrtOverride::GetTypeObjStatic();
}

#pragma cplusplus reset
#pragma pop

/* 80229194 size 0x68 proven: type string AnmObjTexSrtOverride, vtable 802A3D70 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

extern "C" const void *const nw4r_g3d_AnmObjTexSrtNode_vtable[];

/* AnmObjTexSrtNode::~AnmObjTexSrtNode: from here on the object is a AnmObjTexSrtNode again, then the children are released */
static inline void AnmObjTexSrtNode_Destruct(AnmObjTexSrtNode *self) {
    if (self != NULL) {
        *(const void *const **)self = nw4r_g3d_AnmObjTexSrtNode_vtable;
        self->DetachAll();
        AnmObjKind_Destruct(self);
    }
}

/* Destructor of a texture movement animation that combines several children, where the last one wins. The
 * children are detached first, but not deleted. */
extern "C" AnmObjTexSrtOverride *nw4r_g3d_AnmObjTexSrtOverride_dtor(AnmObjTexSrtOverride *self, s16 inCharge) {
    if (self != NULL) {
        AnmObjTexSrtNode_Destruct(self);
    }
    return self;
}

#pragma cplusplus reset
#pragma pop

/* 802291FC size 0x30 proven: type string AnmObjTexSrtNode, vtable 802A3DB8 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the name of the class AnmObjTexSrtNode as text. */
extern "C" const char *nw4r_g3d_AnmObjTexSrtNode_GetTypeName(const AnmObjTexSrtNode *self) {
    return self->GetTypeObj().GetTypeName();
}

#pragma cplusplus reset
#pragma pop

/* 8022922C size 0xC proven: type string AnmObjTexSrtNode, vtable 802A3DB8 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the type of this object, AnmObjTexSrtNode. Used to check types while the program runs. */
extern "C" TypeObj nw4r_g3d_AnmObjTexSrtNode_GetTypeObj(const AnmObjTexSrtNode *self) {
    return AnmObjTexSrtNode::GetTypeObjStatic();
}

#pragma cplusplus reset
#pragma pop

/* 80229238 size 0x30 proven: type string AnmObjTexSrt, base-class vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the name of the class as text. */
extern "C" const char *nw4r_g3d_AnmObjTexSrt_GetTypeName(const AnmObjTexSrt *self) {
    return self->GetTypeObj().GetTypeName();
}

#pragma cplusplus reset
#pragma pop

/* 80229268 size 0xC proven: type string AnmObjTexSrt, base-class vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the type of this object, AnmObjTexSrt. Used to check types while the program runs. */
extern "C" TypeObj nw4r_g3d_AnmObjTexSrt_GetTypeObj(const AnmObjTexSrt *self) {
    return AnmObjTexSrt::GetTypeObjStatic();
}

#pragma cplusplus reset
#pragma pop
