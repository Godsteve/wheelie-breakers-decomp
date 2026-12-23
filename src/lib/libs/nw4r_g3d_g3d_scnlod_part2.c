/* lib/libs/nw4r_g3d_g3d_scnlod_part2.c  0x80240690-0x80240770. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 80240690 size 0x68 proven: vtable 802A4280, RTTI type string ScnLOD */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Tells whether the object can be used as the given type: ScnLOD itself or one of its parent classes. */
extern "C" bool nw4r_g3d_ScnLOD_IsDerivedFrom(const ScnLOD *self, TypeObj type) {
    if (type == ScnLOD::GetTypeObjStatic()) {
        return true;
    }
    return self->ScnGroup::IsDerivedFrom(type);
}

#pragma cplusplus reset
#pragma pop

/* 802406F8 size 0x30 proven: vtable 802A4280, RTTI type string ScnLOD */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the name of the class as text. */
extern "C" const char *nw4r_g3d_ScnLOD_GetTypeName(const ScnLOD *self) {
    return self->GetTypeObj().GetTypeName();
}

#pragma cplusplus reset
#pragma pop

/* 80240728 size 0xC proven: vtable 802A4280, RTTI type string ScnLOD */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the type of this object, ScnLOD. Used to check types while the program runs. */
extern "C" TypeObj nw4r_g3d_ScnLOD_GetTypeObj(const ScnLOD *self) {
    return ScnLOD::GetTypeObjStatic();
}

#pragma cplusplus reset
#pragma pop

/* 80240734 size 0x3C proven: vtable 802A4280, RTTI type string ScnLOD */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

extern "C" void *__dt__Q34nw4r3g3d8ScnGroupFv(ScnGroup *self, s16 inCharge);

/* Destructor of a group that shows one of several models depending on the level of detail. */
extern "C" ScnLOD *nw4r_g3d_ScnLOD_dtor(ScnLOD *self, s16 inCharge) {
    if (self != NULL) {
        __dt__Q34nw4r3g3d8ScnGroupFv(self, 0);
    }
    return self;
}

#pragma cplusplus reset
#pragma pop
