/* lib/libs/nw4r_g3d_g3d_anmchr_3__8022A8A4.c: Bind__Q34nw4r3g3d12AnmObjChrResFQ34nw4r3g3d6ResMdl. Belongs to lib/libs/nw4r_g3d_g3d_anmchr_3.c, kept apart because its declarations differ from its neighbours'. */
/* 8022A8A4 size 0x104 likely: type string AnmObjChrRes, vtable 802A3E48 slot order */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_game -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

/* Based on nw4r/g3d/g3d_anmchr.cpp of doldecomp/ogws (CC0), changed to what this game does. */

namespace nw4r {
namespace g3d {

/* Connects the animation with a model: for every animated node it looks for the node of the same name in the
   model and notes which animation entry moves it. Returns false when not a single name was found. */
bool AnmObjChrRes::Bind(const ResMdl mdl) {
    int numAnim = mRes.GetNumNode();
    bool success = false;

    for (u16 i = 0; i < numAnim; i++) {
        const ResAnmChrNodeData* anim = mRes.GetNodeAnm(i);

        /* The offset points at the characters; the length that belongs to a ResName stands 4 bytes before them. */
        ResName name(ut::AddOffsetToPtr(anim, anim->name - 4));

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
