/* lib/libs/nw4r_g3d_g3d_anmvis_3.c  0x80224F30-0x80224FB0. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 80224F30 size 0x44 proven: type string AnmObjVisRes, vtable 802A3A60 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Destructor of a visibility animation that plays data from a file. */
extern "C" AnmObjVisRes *nw4r_g3d_AnmObjVisRes_dtor(AnmObjVisRes *self, s16 inCharge) {
    if (self != NULL) {
        AnmObjKind_Destruct(self);
    }
    return self;
}

#pragma cplusplus reset
#pragma pop

/* 80224F74 size 0x30 proven: type string AnmObjVis, base-class vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the name of the class as text. */
extern "C" const char *nw4r_g3d_AnmObjVis_GetTypeName(const AnmObjVis *self) {
    return self->GetTypeObj().GetTypeName();
}

#pragma cplusplus reset
#pragma pop

/* 80224FA4 size 0xC proven: type string AnmObjVis, base-class vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the type of this object, AnmObjVis. Used to check types while the program runs. */
extern "C" TypeObj nw4r_g3d_AnmObjVis_GetTypeObj(const AnmObjVis *self) {
    return AnmObjVis::GetTypeObjStatic();
}

#pragma cplusplus reset
#pragma pop
