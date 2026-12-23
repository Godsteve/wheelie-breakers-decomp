/* lib/libs/nw4r_g3d_g3d_anmtexpat_3__80227494.c: SetUpdateRate__Q34nw4r3g3d15AnmObjTexPatResFf. Belongs to lib/libs/nw4r_g3d_g3d_anmtexpat_3.c, kept apart because its declarations differ from its neighbours'. */
/* 80227494 size 0xB4 likely: type string AnmObjTexPatRes, vtable 802A3C08 slot order */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_layout -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

namespace nw4r {
namespace g3d {

/* Helper from the same source file; the compiler builds it into the function below. */
inline void AnmObjTexPatRes::UpdateCache() {
    f32 frame = GetFrm();

    for (u32 i = 0; i < mNumBinding; i++) {
        u16 bind = mpBinding[i];

        if (!(bind & BINDING_UNDEFINED)) {
            u32 id = bind & BINDING_ID_MASK;
            mRes.GetAnmResult(&mpResultCache[id], id, frame);
        }
    }
}

/* Sets the playing speed. An animation that is stopped no longer refreshes its stored results in
 * UpdateFrame, so they are brought up to date once more here. */
void AnmObjTexPatRes::SetUpdateRate(f32 rate) {
    SetRate(rate);

    if (rate == 0.0f && mpResultCache != NULL) {
        UpdateCache();
    }
}

} // namespace g3d
} // namespace nw4r
