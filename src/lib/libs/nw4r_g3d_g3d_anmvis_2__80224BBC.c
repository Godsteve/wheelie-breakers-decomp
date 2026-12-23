/* lib/libs/nw4r_g3d_g3d_anmvis_2__80224BBC.c: Bind__Q34nw4r3g3d12AnmObjVisResFQ34nw4r3g3d6ResMdl. Belongs to lib/libs/nw4r_g3d_g3d_anmvis_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80224BBC size 0x104 likely: type string AnmObjVisRes, vtable 802A3A60 slot order */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_layout -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

namespace nw4r {
namespace g3d {

/* Connects the visibility animation with a model: for each animated node the model is searched for a node of
 * the same name, and the index of its animation data is noted under the node's number. */
bool AnmObjVisRes::Bind(ResMdl mdl) {
    int numAnim = mRes.GetNumNode();
    bool success = false;

    for (u16 i = 0; i < numAnim; i++) {
        const ResAnmVisAnmData* pData = mRes.GetNodeAnm(i);

        // The name's length is stored in the four bytes in front of its text.
        ResName name(ut::AddOffsetToPtr(pData, pData->name - 4));

        ResNode node = mdl.GetResNode(name);
        if (!node.IsValid()) {
            continue;
        }

        mpBinding[node.GetID()] = i;
        success = true;
    }

    SetAnmFlag(FLAG_ANM_BOUND, true);
    return success;
}

} // namespace g3d
} // namespace nw4r
