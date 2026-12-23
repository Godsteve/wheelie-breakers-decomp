/* lib/libs/nw4r_g3d_g3d_scnmdlsmpl_4.c  0x8023DA70-0x8023DB14. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 8023DA70 size 0x68 proven: RTTI type string */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Tells whether the object can be used as the given type: ScnMdlSimple itself or one of its parent classes. */
extern "C" bool nw4r_g3d_ScnMdlSimple_IsDerivedFrom(const ScnMdlSimple *self, TypeObj type) {
    if (type == ScnMdlSimple::GetTypeObjStatic()) {
        return true;
    }
    return self->ScnLeaf::IsDerivedFrom(type);
}

#pragma cplusplus reset
#pragma pop

/* 8023DAD8 size 0x30 proven: RTTI type string */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the name of the class as text. */
extern "C" const char *nw4r_g3d_ScnMdlSimple_GetTypeName(const ScnMdlSimple *self) {
    return self->GetTypeObj().GetTypeName();
}

#pragma cplusplus reset
#pragma pop

/* 8023DB08 size 0xC proven: RTTI type string */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the type of this object, ScnMdlSimple. Used to check types while the program runs. */
extern "C" TypeObj nw4r_g3d_ScnMdlSimple_GetTypeObj(const ScnMdlSimple *self) {
    return ScnMdlSimple::GetTypeObjStatic();
}

#pragma cplusplus reset
#pragma pop
