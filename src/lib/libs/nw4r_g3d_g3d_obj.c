/* lib/libs/nw4r_g3d_g3d_obj.c  0x8022BEDC-0x8022BF18. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 8022BEDC size 0x30 proven: RTTI type string G3dObj, vtable 802A4048 */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the name of the class as text. */
extern "C" const char *nw4r_g3d_G3dObj_GetTypeName(const G3dObj *self) {
    return self->GetTypeObj().GetTypeName();
}

#pragma cplusplus reset
#pragma pop

/* 8022BF0C size 0xC proven: RTTI type string G3dObj, vtable 802A4048 */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the type of this object, G3dObj. Used to check types while the program runs. */
extern "C" TypeObj nw4r_g3d_G3dObj_GetTypeObj(const G3dObj *self) {
    return G3dObj::GetTypeObjStatic();
}

#pragma cplusplus reset
#pragma pop
