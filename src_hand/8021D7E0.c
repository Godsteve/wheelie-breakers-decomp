#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
namespace nw4r {
namespace g3d {

WB_RES_HANDLE(ResVtxFurPos);

/* Finds the positions of a fur effect in the model by their number. */
extern "C" ResVtxFurPos nw4r_g3d_ResMdl_GetResVtxFurPos_int(const ResMdl *self, int index) {
    return ResVtxFurPos(self->ofs_to_obj<ResDic>(self->ref().ofsVtxFurPosDic)[index]);
}

}
}
#pragma cplusplus reset
