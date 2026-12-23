/* lib/libs/nw4r_g3d_g3d_anmshp_3.c  0x8022B900-0x8022BAC8. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 8022B900 size 0x54 likely: type string AnmObjShpRes, vtable 802A3FA8 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Handles messages from the scene: move on to the next frame, or note that the parent of this object has
 * changed. */
extern "C" void nw4r_g3d_AnmObjShpRes_G3dProc(AnmObjShpRes *self, u32 task, u32 param, void *info) {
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

/* 8022B954 size 0x68 proven: type string AnmObjShpRes, vtable 802A3FA8 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Tells whether the object can be used as the given type: AnmObjShpRes itself or one of its parent classes. */
extern "C" bool nw4r_g3d_AnmObjShpRes_IsDerivedFrom(const AnmObjShpRes *self, TypeObj type) {
    if (type == AnmObjShpRes::GetTypeObjStatic()) {
        return true;
    }
    return self->AnmObjShp::IsDerivedFrom(type);
}

#pragma cplusplus reset
#pragma pop

/* 8022B9BC size 0x50 proven: type string AnmObjShp, base-class vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Tells whether the object can be used as the given type: AnmObjShp itself or one of its parent classes. */
extern "C" bool nw4r_g3d_AnmObjShp_IsDerivedFrom(const AnmObjShp *self, TypeObj type) {
    if (type == AnmObjShp::GetTypeObjStatic()) {
        return true;
    }
    return self->AnmObj::IsDerivedFrom(type);
}

#pragma cplusplus reset
#pragma pop

/* 8022BA0C size 0x30 proven: type string AnmObjShpRes, vtable 802A3FA8 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the name of the class AnmObjShpRes as text. */
extern "C" const char *nw4r_g3d_AnmObjShpRes_GetTypeName(const AnmObjShpRes *self) {
    return self->GetTypeObj().GetTypeName();
}

#pragma cplusplus reset
#pragma pop

/* 8022BA3C size 0xC proven: type string AnmObjShpRes, vtable 802A3FA8 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the type of this object, AnmObjShpRes. Used to check types while the program runs. */
extern "C" TypeObj nw4r_g3d_AnmObjShpRes_GetTypeObj(const AnmObjShpRes *self) {
    return AnmObjShpRes::GetTypeObjStatic();
}

#pragma cplusplus reset
#pragma pop

/* 8022BA48 size 0x44 proven: type string AnmObjShpRes, vtable 802A3FA8 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Destructor of a shape change animation that plays data from a file. */
extern "C" AnmObjShpRes *nw4r_g3d_AnmObjShpRes_dtor(AnmObjShpRes *self, s16 inCharge) {
    if (self != NULL) {
        AnmObjKind_Destruct(self);
    }
    return self;
}

#pragma cplusplus reset
#pragma pop

/* 8022BA8C size 0x30 proven: type string AnmObjShp, base-class vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the name of the class as text. */
extern "C" const char *nw4r_g3d_AnmObjShp_GetTypeName(const AnmObjShp *self) {
    return self->GetTypeObj().GetTypeName();
}

#pragma cplusplus reset
#pragma pop

/* 8022BABC size 0xC proven: type string AnmObjShp, base-class vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the type of this object, AnmObjShp. Used to check types while the program runs. */
extern "C" TypeObj nw4r_g3d_AnmObjShp_GetTypeObj(const AnmObjShp *self) {
    return AnmObjShp::GetTypeObjStatic();
}

#pragma cplusplus reset
#pragma pop
