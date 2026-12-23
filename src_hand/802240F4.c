#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
namespace nw4r {
namespace g3d {

extern "C" WB_RES_NAME(lbl_802A3A20);   /* "Fogs(NW4R)" */

/* Finds an animated fog of the scene by its number. The result is empty when there are none. */
extern "C" ResAnmFog nw4r_g3d_ResAnmScn_GetResAnmFog_idx(const ResAnmScn *self, int index) {
    ResAnmScn scn = *self;
    void *fogs = scn.ofs_to_obj<ResDic>(scn.ref().ofsTopLevelDic)[ResName(&lbl_802A3A20)];

    if (fogs != NULL) {
        return ResAnmFog(ResDic(fogs)[index]);
    }
    return ResAnmFog(NULL);
}

}
}
#pragma cplusplus reset
