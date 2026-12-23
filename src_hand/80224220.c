#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
namespace nw4r {
namespace g3d {

extern "C" WB_RES_NAME(lbl_802A3A40);   /* "Cameras(NW4R)" */

/* Finds an animated camera of the scene by its number. The result is empty when there are none. */
extern "C" ResAnmCamera nw4r_g3d_ResAnmScn_GetResAnmCamera_idx(const ResAnmScn *self, int index) {
    ResAnmScn scn = *self;
    void *cameras = scn.ofs_to_obj<ResDic>(scn.ref().ofsTopLevelDic)[ResName(&lbl_802A3A40)];

    if (cameras != NULL) {
        return ResAnmCamera(ResDic(cameras)[index]);
    }
    return ResAnmCamera(NULL);
}

}
}
#pragma cplusplus reset
