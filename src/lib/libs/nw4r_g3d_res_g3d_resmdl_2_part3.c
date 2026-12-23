/* lib/libs/nw4r_g3d_res_g3d_resmdl_2_part3.c  0x8021DB48-0x8021DC54. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 8021DB48 size 0x10C guess: second bind variant called by the game */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
namespace nw4r {
namespace g3d {

#pragma use_lmw_stmw off

extern "C" {
bool BindTex__Q34nw4r3g3d6ResMatFQ34nw4r3g3d6ResTex(ResMat *self, ResTex texture);
}

/* Connects one texture with all materials of the model that use it. Returns false when BindTex reported a
 * failure for any material. */
extern "C" bool nw4r_g3d_ResMdl_BindTexture(ResMdl *self, ResTex texture) {
    u32 i;
    bool success = true;
    u32 numMaterials = self->ofs_to_obj<ResDic>(self->ref().ofsMatDic).GetNumData();

    for (i = 0; i < numMaterials; i++) {
        ResMat material(self->ofs_to_obj<ResDic>(self->ref().ofsMatDic)[(int)i]);
        /* go on after a failure, so that all other materials still get the texture */
        success = BindTex__Q34nw4r3g3d6ResMatFQ34nw4r3g3d6ResTex(&material, texture) && success;
    }
    return success;
}

}
}
#pragma cplusplus reset
#pragma pop
