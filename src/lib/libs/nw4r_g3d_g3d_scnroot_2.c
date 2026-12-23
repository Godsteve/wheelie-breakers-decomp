/* lib/libs/nw4r_g3d_g3d_scnroot_2.c  0x8023BBEC-0x8023BCE8. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void __dl__FPv(s32 arg0);
s32 nw4r_g3d_G3DScnObjGather_CheckStatus(void);
void nw4r_g3d_G3DScnObjGather_Clear(void *arg0);
s32 nw4r_g3d_G3DScnObjGather_dtor(s32 arg0, s32 arg1);

/* 8023BBEC size 0x8 guess: vtable 802A4158 slot order */
s32 nw4r_g3d_G3DScnObjGather_CheckStatus(void) {
    return 0;
}

/* 8023BBF4 size 0x10 likely: vtable 802A4158 slot order */
void nw4r_g3d_G3DScnObjGather_Clear(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
}

/* 8023BC04 size 0x40 likely: vtable 802A4158 slot order */
s32 nw4r_g3d_G3DScnObjGather_dtor(s32 arg0, s32 arg1) {
    if ((arg0 != 0) && (arg1 > 0)) {
        __dl__FPv(arg0);
    }
    return arg0;
}

/* 8023BC44 size 0x68 proven: RTTI type string */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Tells whether the object can be used as the given type: ScnRoot itself or one of its parent classes. */
extern "C" bool nw4r_g3d_ScnRoot_IsDerivedFrom(const ScnRoot *self, TypeObj type) {
    if (type == ScnRoot::GetTypeObjStatic()) {
        return true;
    }
    return self->ScnGroup::IsDerivedFrom(type);
}

#pragma cplusplus reset
#pragma pop

/* 8023BCAC size 0x30 proven: RTTI type string */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the name of the class as text. */
extern "C" const char *nw4r_g3d_ScnRoot_GetTypeName(const ScnRoot *self) {
    return self->GetTypeObj().GetTypeName();
}

#pragma cplusplus reset
#pragma pop

/* 8023BCDC size 0xC proven: RTTI type string */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the type of this object, ScnRoot. Used to check types while the program runs. */
extern "C" TypeObj nw4r_g3d_ScnRoot_GetTypeObj(const ScnRoot *self) {
    return ScnRoot::GetTypeObjStatic();
}

#pragma cplusplus reset
#pragma pop
