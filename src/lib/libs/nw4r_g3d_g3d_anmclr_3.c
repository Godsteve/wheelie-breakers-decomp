/* lib/libs/nw4r_g3d_g3d_anmclr_3.c  0x802264D4-0x8022680C. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 802264D4 size 0x68 proven: type string AnmObjMatClrRes, vtable 802A3AE8 slot order */
#pragma push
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
#pragma pop

/* 8022653C size 0x50 proven: type string AnmObjMatClr, base-class vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Tells whether the object can be used as the given type: AnmObjMatClr itself or one of its parent classes. */
extern "C" bool nw4r_g3d_AnmObjMatClr_IsDerivedFrom(const AnmObjMatClr *self, TypeObj type) {
    if (type == AnmObjMatClr::GetTypeObjStatic()) {
        return true;
    }
    return self->AnmObj::IsDerivedFrom(type);
}

#pragma cplusplus reset
#pragma pop

/* 8022658C size 0x30 proven: type string AnmObjMatClrRes, vtable 802A3AE8 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the name of the class AnmObjMatClrRes as text. */
extern "C" const char *nw4r_g3d_AnmObjMatClrRes_GetTypeName(const AnmObjMatClrRes *self) {
    return self->GetTypeObj().GetTypeName();
}

#pragma cplusplus reset
#pragma pop

/* 802265BC size 0xC proven: type string AnmObjMatClrRes, vtable 802A3AE8 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the type of this object, AnmObjMatClrRes. Used to check types while the program runs. */
extern "C" TypeObj nw4r_g3d_AnmObjMatClrRes_GetTypeObj(const AnmObjMatClrRes *self) {
    return AnmObjMatClrRes::GetTypeObjStatic();
}

#pragma cplusplus reset
#pragma pop

/* 802265C8 size 0x44 proven: type string AnmObjMatClrRes, vtable 802A3AE8 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Destructor of a material colour animation that plays data from a file. */
extern "C" AnmObjMatClrRes *nw4r_g3d_AnmObjMatClrRes_dtor(AnmObjMatClrRes *self, s16 inCharge) {
    if (self != NULL) {
        AnmObjKind_Destruct(self);
    }
    return self;
}

#pragma cplusplus reset
#pragma pop

/* 8022660C size 0x7C proven: type string AnmObjMatClrOverride, vtable 802A3B30 slot order */
#pragma push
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
#pragma pop

/* 80226688 size 0x68 proven: type string AnmObjMatClrNode, vtable 802A3B78 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Tells whether the object can be used as the given type: AnmObjMatClrNode itself or one of its parent classes. */
extern "C" bool nw4r_g3d_AnmObjMatClrNode_IsDerivedFrom(const AnmObjMatClrNode *self, TypeObj type) {
    if (type == AnmObjMatClrNode::GetTypeObjStatic()) {
        return true;
    }
    return self->AnmObjMatClr::IsDerivedFrom(type);
}

#pragma cplusplus reset
#pragma pop

/* 802266F0 size 0x30 proven: type string AnmObjMatClrOverride, vtable 802A3B30 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the name of the class AnmObjMatClrOverride as text. */
extern "C" const char *nw4r_g3d_AnmObjMatClrOverride_GetTypeName(const AnmObjMatClrOverride *self) {
    return self->GetTypeObj().GetTypeName();
}

#pragma cplusplus reset
#pragma pop

/* 80226720 size 0xC proven: type string AnmObjMatClrOverride, vtable 802A3B30 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the type of this object, AnmObjMatClrOverride. Used to check types while the program runs. */
extern "C" TypeObj nw4r_g3d_AnmObjMatClrOverride_GetTypeObj(const AnmObjMatClrOverride *self) {
    return AnmObjMatClrOverride::GetTypeObjStatic();
}

#pragma cplusplus reset
#pragma pop

/* 8022672C size 0x68 proven: type string AnmObjMatClrOverride, vtable 802A3B30 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

extern "C" const void *const nw4r_g3d_AnmObjMatClrNode_vtable[];

/* AnmObjMatClrNode::~AnmObjMatClrNode: from here on the object is a AnmObjMatClrNode again, then the children are released */
static inline void AnmObjMatClrNode_Destruct(AnmObjMatClrNode *self) {
    if (self != NULL) {
        *(const void *const **)self = nw4r_g3d_AnmObjMatClrNode_vtable;
        self->DetachAll();
        AnmObjKind_Destruct(self);
    }
}

/* Destructor of a material colour animation that combines several children, where the last one wins. The
 * children are detached first, but not deleted. */
extern "C" AnmObjMatClrOverride *nw4r_g3d_AnmObjMatClrOverride_dtor(AnmObjMatClrOverride *self, s16 inCharge) {
    if (self != NULL) {
        AnmObjMatClrNode_Destruct(self);
    }
    return self;
}

#pragma cplusplus reset
#pragma pop

/* 80226794 size 0x30 proven: type string AnmObjMatClrNode, vtable 802A3B78 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the name of the class AnmObjMatClrNode as text. */
extern "C" const char *nw4r_g3d_AnmObjMatClrNode_GetTypeName(const AnmObjMatClrNode *self) {
    return self->GetTypeObj().GetTypeName();
}

#pragma cplusplus reset
#pragma pop

/* 802267C4 size 0xC proven: type string AnmObjMatClrNode, vtable 802A3B78 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the type of this object, AnmObjMatClrNode. Used to check types while the program runs. */
extern "C" TypeObj nw4r_g3d_AnmObjMatClrNode_GetTypeObj(const AnmObjMatClrNode *self) {
    return AnmObjMatClrNode::GetTypeObjStatic();
}

#pragma cplusplus reset
#pragma pop

/* 802267D0 size 0x30 proven: type string AnmObjMatClr, base-class vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the name of the class as text. */
extern "C" const char *nw4r_g3d_AnmObjMatClr_GetTypeName(const AnmObjMatClr *self) {
    return self->GetTypeObj().GetTypeName();
}

#pragma cplusplus reset
#pragma pop

/* 80226800 size 0xC proven: type string AnmObjMatClr, base-class vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the type of this object, AnmObjMatClr. Used to check types while the program runs. */
extern "C" TypeObj nw4r_g3d_AnmObjMatClr_GetTypeObj(const AnmObjMatClr *self) {
    return AnmObjMatClr::GetTypeObjStatic();
}

#pragma cplusplus reset
#pragma pop
