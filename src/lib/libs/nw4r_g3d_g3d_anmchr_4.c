/* lib/libs/nw4r_g3d_g3d_anmchr_4.c  0x8022ADE0-0x8022B16C. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 8022ADE0 size 0x54 likely: type string AnmObjChrRes, vtable 802A3E48 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Handles messages from the scene: move on to the next frame, or note that the parent of this object has
 * changed. */
extern "C" void nw4r_g3d_AnmObjChrRes_G3dProc(AnmObjChrRes *self, u32 task, u32 param, void *info) {
    switch (task) {
    case G3DPROC_UPDATEFRAME:
        self->UpdateFrame();
        break;
    case G3DPROC_DETACH_PARENT:
        self->parent = NULL;
        break;
    case G3DPROC_ATTACH_PARENT:
        self->parent = (G3dObj *)info;
        break;
    }
}

#pragma cplusplus reset
#pragma pop

/* 8022AE34 size 0x68 proven: type string AnmObjChrRes, vtable 802A3E48 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Tells whether the object can be used as the given type: AnmObjChrRes itself or one of its parent classes. */
extern "C" bool nw4r_g3d_AnmObjChrRes_IsDerivedFrom(const AnmObjChrRes *self, TypeObj type) {
    if (type == AnmObjChrRes::GetTypeObjStatic()) {
        return true;
    }
    return self->AnmObjChr::IsDerivedFrom(type);
}

#pragma cplusplus reset
#pragma pop

/* 8022AE9C size 0x50 proven: type string AnmObjChr, base-class vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Tells whether the object can be used as the given type: AnmObjChr itself or one of its parent classes. */
extern "C" bool nw4r_g3d_AnmObjChr_IsDerivedFrom(const AnmObjChr *self, TypeObj type) {
    if (type == AnmObjChr::GetTypeObjStatic()) {
        return true;
    }
    return self->AnmObj::IsDerivedFrom(type);
}

#pragma cplusplus reset
#pragma pop

/* 8022AEEC size 0x30 proven: type string AnmObjChrRes, vtable 802A3E48 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the name of the class AnmObjChrRes as text. */
extern "C" const char *nw4r_g3d_AnmObjChrRes_GetTypeName(const AnmObjChrRes *self) {
    return self->GetTypeObj().GetTypeName();
}

#pragma cplusplus reset
#pragma pop

/* 8022AF1C size 0xC proven: type string AnmObjChrRes, vtable 802A3E48 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the type of this object, AnmObjChrRes. Used to check types while the program runs. */
extern "C" TypeObj nw4r_g3d_AnmObjChrRes_GetTypeObj(const AnmObjChrRes *self) {
    return AnmObjChrRes::GetTypeObjStatic();
}

#pragma cplusplus reset
#pragma pop

/* 8022AF28 size 0x44 proven: type string AnmObjChrRes, vtable 802A3E48 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Destructor of a bone animation that plays data from a file. */
extern "C" AnmObjChrRes *nw4r_g3d_AnmObjChrRes_dtor(AnmObjChrRes *self, s16 inCharge) {
    if (self != NULL) {
        AnmObjKind_Destruct(self);
    }
    return self;
}

#pragma cplusplus reset
#pragma pop

/* 8022AF6C size 0x7C proven: type string AnmObjChrBlend, vtable 802A3EA0 slot order */
#pragma push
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
#pragma pop

/* 8022AFE8 size 0x68 proven: type string AnmObjChrNode, vtable 802A3EF8 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Tells whether the object can be used as the given type: AnmObjChrNode itself or one of its parent classes. */
extern "C" bool nw4r_g3d_AnmObjChrNode_IsDerivedFrom(const AnmObjChrNode *self, TypeObj type) {
    if (type == AnmObjChrNode::GetTypeObjStatic()) {
        return true;
    }
    return self->AnmObjChr::IsDerivedFrom(type);
}

#pragma cplusplus reset
#pragma pop

/* 8022B050 size 0x30 proven: type string AnmObjChrBlend, vtable 802A3EA0 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the name of the class AnmObjChrBlend as text. */
extern "C" const char *nw4r_g3d_AnmObjChrBlend_GetTypeName(const AnmObjChrBlend *self) {
    return self->GetTypeObj().GetTypeName();
}

#pragma cplusplus reset
#pragma pop

/* 8022B080 size 0xC proven: type string AnmObjChrBlend, vtable 802A3EA0 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the type of this object, AnmObjChrBlend. Used to check types while the program runs. */
extern "C" TypeObj nw4r_g3d_AnmObjChrBlend_GetTypeObj(const AnmObjChrBlend *self) {
    return AnmObjChrBlend::GetTypeObjStatic();
}

#pragma cplusplus reset
#pragma pop

/* 8022B08C size 0x68 proven: type string AnmObjChrBlend, vtable 802A3EA0 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

extern "C" const void *const nw4r_g3d_AnmObjChrNode_vtable[];

/* AnmObjChrNode::~AnmObjChrNode: from here on the object is a AnmObjChrNode again, then the children are released */
static inline void AnmObjChrNode_Destruct(AnmObjChrNode *self) {
    if (self != NULL) {
        *(const void *const **)self = nw4r_g3d_AnmObjChrNode_vtable;
        self->DetachAll();
        AnmObjKind_Destruct(self);
    }
}

/* Destructor of a bone animation that mixes several children. The children are detached first, but not deleted. */
extern "C" AnmObjChrBlend *nw4r_g3d_AnmObjChrBlend_dtor(AnmObjChrBlend *self, s16 inCharge) {
    if (self != NULL) {
        AnmObjChrNode_Destruct(self);
    }
    return self;
}

#pragma cplusplus reset
#pragma pop

/* 8022B0F4 size 0x30 proven: type string AnmObjChrNode, vtable 802A3EF8 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the name of the class AnmObjChrNode as text. */
extern "C" const char *nw4r_g3d_AnmObjChrNode_GetTypeName(const AnmObjChrNode *self) {
    return self->GetTypeObj().GetTypeName();
}

#pragma cplusplus reset
#pragma pop

/* 8022B124 size 0xC proven: type string AnmObjChrNode, vtable 802A3EF8 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the type of this object, AnmObjChrNode. Used to check types while the program runs. */
extern "C" TypeObj nw4r_g3d_AnmObjChrNode_GetTypeObj(const AnmObjChrNode *self) {
    return AnmObjChrNode::GetTypeObjStatic();
}

#pragma cplusplus reset
#pragma pop

/* 8022B130 size 0x30 proven: type string AnmObjChr, base-class vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the name of the class as text. */
extern "C" const char *nw4r_g3d_AnmObjChr_GetTypeName(const AnmObjChr *self) {
    return self->GetTypeObj().GetTypeName();
}

#pragma cplusplus reset
#pragma pop

/* 8022B160 size 0xC proven: type string AnmObjChr, base-class vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the type of this object, AnmObjChr. Used to check types while the program runs. */
extern "C" TypeObj nw4r_g3d_AnmObjChr_GetTypeObj(const AnmObjChr *self) {
    return AnmObjChr::GetTypeObjStatic();
}

#pragma cplusplus reset
#pragma pop
