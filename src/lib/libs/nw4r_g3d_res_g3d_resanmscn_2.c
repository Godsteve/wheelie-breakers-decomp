/* lib/libs/nw4r_g3d_res_g3d_resanmscn_2.c  0x80223DCC-0x80223E8C. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 80223DCC size 0x60 proven: own dictionary string AmbLights / Lights / Fogs / Cameras */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
namespace nw4r {
namespace g3d {

extern "C" WB_RES_NAME(lbl_802A3A20);   /* "Fogs(NW4R)" */

/* Tells whether the scene animation contains fog. */
extern "C" bool nw4r_g3d_ResAnmScn_HasResAnmFog(const ResAnmScn *self) {
    ResAnmScn scn = *self;
    return scn.ofs_to_obj<ResDic>(scn.ref().ofsTopLevelDic)[ResName(&lbl_802A3A20)] != NULL;
}

}
}
#pragma cplusplus reset
#pragma pop

/* 80223E2C size 0x60 proven: own dictionary string AmbLights / Lights / Fogs / Cameras */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
namespace nw4r {
namespace g3d {

extern "C" WB_RES_NAME(lbl_802A3A40);   /* "Cameras(NW4R)" */

/* Tells whether the scene animation contains cameras. */
extern "C" bool nw4r_g3d_ResAnmScn_HasResAnmCamera(const ResAnmScn *self) {
    ResAnmScn scn = *self;
    return scn.ofs_to_obj<ResDic>(scn.ref().ofsTopLevelDic)[ResName(&lbl_802A3A40)] != NULL;
}

}
}
#pragma cplusplus reset
#pragma pop
