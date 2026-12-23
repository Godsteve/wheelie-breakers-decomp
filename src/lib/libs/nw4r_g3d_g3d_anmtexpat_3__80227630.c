/* lib/libs/nw4r_g3d_g3d_anmtexpat_3__80227630.c: Bind__Q34nw4r3g3d15AnmObjTexPatResFQ34nw4r3g3d6ResMdl. Belongs to lib/libs/nw4r_g3d_g3d_anmtexpat_3.c, kept apart because its declarations differ from its neighbours'. */
/* 80227630 size 0xF8 likely: type string AnmObjTexPatRes, vtable 802A3C08 slot order */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_layout -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

namespace nw4r {
namespace g3d {

/* Connects the texture pattern animation with a model: for each animated material the model is searched for a
 * material of the same name, and the index of its animation data is noted under the material's number. */
bool AnmObjTexPatRes::Bind(const ResMdl mdl) {
    int numAnim = mRes.GetNumMaterial();
    bool success = false;

    for (u16 i = 0; i < numAnim; i++) {
        const ResAnmTexPatMatData* pData = mRes.GetMatAnm(i);

        // The name's length is stored in the four bytes in front of its text.
        ResName name(ut::AddOffsetToPtr(pData, pData->name - 4));

        ResMat mat = mdl.GetResMat(name);
        if (!mat.IsValid()) {
            continue;
        }

        mpBinding[mat.GetID()] = i;
        success = true;
    }

    SetAnmFlag(FLAG_ANM_BOUND, true);
    return success;
}

} // namespace g3d
} // namespace nw4r
