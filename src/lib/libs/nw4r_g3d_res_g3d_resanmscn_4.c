/* lib/libs/nw4r_g3d_res_g3d_resanmscn_4.c  0x80224048-0x802241A0. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 80224048 size 0xAC likely: own dictionary string AmbLights / Lights / Fogs / Cameras */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
namespace nw4r {
namespace g3d {

extern "C" WB_RES_NAME(lbl_802A3A00);   /* "Lights(NW4R)" */

/* Finds an animated light of the scene by its number. The result is empty when there are none. */
extern "C" ResAnmLight nw4r_g3d_ResAnmScn_GetResAnmLight_idx(const ResAnmScn *self, int index) {
    ResAnmScn scn = *self;
    void *lights = scn.ofs_to_obj<ResDic>(scn.ref().ofsTopLevelDic)[ResName(&lbl_802A3A00)];

    if (lights != NULL) {
        return ResAnmLight(ResDic(lights)[index]);
    }
    return ResAnmLight(NULL);
}

}
}
#pragma cplusplus reset
#pragma pop

/* 802240F4 size 0xAC likely: own dictionary string AmbLights / Lights / Fogs / Cameras */
#pragma push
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
#pragma pop
