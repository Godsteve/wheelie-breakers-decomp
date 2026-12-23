#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
namespace nw4r {
namespace g3d {

/* Returns the number of shapes in the model. */
extern "C" u32 GetResShpNumEntries__Q34nw4r3g3d6ResMdlCFv(const ResMdl *self) {
    return self->ofs_to_obj<ResDic>(self->ref().ofsShpDic).GetNumData();
}

}
}
#pragma cplusplus reset
