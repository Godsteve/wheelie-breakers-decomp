/* lib/libs/nw4r_g3d_g3d_anmshp_2__8022B5F0.c: UpdateFrame__Q34nw4r3g3d12AnmObjShpResFv. Belongs to lib/libs/nw4r_g3d_g3d_anmshp_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8022B5F0 size 0xE4 likely: type string AnmObjShpRes, vtable 802A3FA8 slot order */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_game -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

/* Based on nw4r/g3d/g3d_anmshp.cpp of doldecomp/ogws (CC0), changed to what this game does. */

namespace nw4r {
namespace g3d {

/* Calculates the vertices of every bound group for the current frame and keeps the results. */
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

/* Moves the animation on by one step. With speed 0 it stands still and the stored results stay valid. */
void AnmObjShpRes::UpdateFrame() {
    if (GetRate() == 0.0f) {
        return;
    }

    UpdateFrm();

    if (mpResultCache != NULL) {
        UpdateCache();
    }
}

} // namespace g3d
} // namespace nw4r
