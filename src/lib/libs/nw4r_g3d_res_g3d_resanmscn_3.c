/* lib/libs/nw4r_g3d_res_g3d_resanmscn_3.c  0x80223F14-0x80223FC0. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 80223F14 size 0xAC likely: own dictionary string AmbLights / Lights / Fogs / Cameras */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
namespace nw4r {
namespace g3d {

WB_RES_NAME_DEF(ResNameData_AmbLights, "AmbLights(NW4R)");

/* Finds an animated ambient light of the scene by its number. The result is empty when there are none. */
extern "C" ResAnmAmbLight nw4r_g3d_ResAnmScn_GetResAnmAmbLight_idx(const ResAnmScn *self, int index) {
    ResAnmScn scn = *self;
    void *ambLights = scn.ofs_to_obj<ResDic>(scn.ref().ofsTopLevelDic)[ResName(&ResNameData_AmbLights)];

    if (ambLights != NULL) {
        return ResAnmAmbLight(ResDic(ambLights)[index]);
    }
    return ResAnmAmbLight(NULL);
}

}
}
#pragma cplusplus reset
#pragma pop
