/* lib/libs/nw4r_g3d_g3d_scnobj_4.c  0x8023A394-0x8023A3D0. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 8023A394 size 0x30 proven: RTTI type string ScnObj / ScnLeaf / ScnGroup, vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the name of the class as text. */
extern "C" const char *nw4r_g3d_ScnObj_GetTypeName(const ScnObj *self) {
    return self->GetTypeObj().GetTypeName();
}

#pragma cplusplus reset
#pragma pop

/* 8023A3C4 size 0xC proven: RTTI type string ScnObj / ScnLeaf / ScnGroup, vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the type of this object, ScnObj. Used to check types while the program runs. */
extern "C" TypeObj nw4r_g3d_ScnObj_GetTypeObj(const ScnObj *self) {
    return ScnObj::GetTypeObjStatic();
}

#pragma cplusplus reset
#pragma pop
