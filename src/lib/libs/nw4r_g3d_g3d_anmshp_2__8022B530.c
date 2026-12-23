/* lib/libs/nw4r_g3d_g3d_anmshp_2__8022B530.c: SetUpdateRate__Q34nw4r3g3d12AnmObjShpResFf. Belongs to lib/libs/nw4r_g3d_g3d_anmshp_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8022B530 size 0xB8 likely: type string AnmObjShpRes, vtable 802A3FA8 slot order */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_game -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

/* Based on nw4r/g3d/g3d_anmshp.cpp of doldecomp/ogws (CC0), changed to what this game does. */

namespace nw4r {
namespace g3d {

/* Works out the current frame for all bound shapes and keeps the results. */
inline void AnmObjShpRes::UpdateCache() {
    f32 frame = GetFrm();

    for (u32 i = 0; i < mNumBinding; i++) {
        u16 bind = mpBinding[i];

        if (!(bind & BINDING_UNDEFINED)) {
            u32 id = bind & BINDING_ID_MASK;
            mRes.GetAnmResult(&mpResultCache[id], id, frame, mpVtxSetArray);
        }
    }
}

/* Sets the speed of the animation. UpdateFrame does nothing any more once the speed is 0, so the stored results
   are brought up to date here for the last time. */
void AnmObjShpRes::SetUpdateRate(f32 rate) {
    SetRate(rate);

    if (rate == 0.0f && mpResultCache != NULL) {
        UpdateCache();
    }
}

} // namespace g3d
} // namespace nw4r
