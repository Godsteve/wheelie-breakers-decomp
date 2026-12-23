/* lib/libs/nw4r_g3d_g3d_anmtexsrt_2__80228A54.c: UpdateFrame__Q34nw4r3g3d15AnmObjTexSrtResFv. Belongs to lib/libs/nw4r_g3d_g3d_anmtexsrt_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80228A54 size 0xE0 likely: type string AnmObjTexSrtRes, vtable 802A3D28 slot order */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_layout -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

namespace nw4r {
namespace g3d {

/* Helper from the same source file; the compiler builds it into the function below. */
inline void AnmObjTexSrtRes::UpdateCache() {
    f32 frame = GetFrm();

    for (u32 i = 0; i < mNumBinding; i++) {
        u16 bind = mpBinding[i];

        if (!(bind & BINDING_UNDEFINED)) {
            u32 id = bind & BINDING_ID_MASK;
            mRes.GetAnmResult(&mpResultCache[id], id, frame);
        }
    }
}

/* Moves the animation on by one frame and works out the stored results again. A stopped animation has
 * nothing to do. */
void AnmObjTexSrtRes::UpdateFrame() {
    if (GetRate() != 0.0f) {
        UpdateFrm();

        if (mpResultCache != NULL) {
            UpdateCache();
        }
    }
}

} // namespace g3d
} // namespace nw4r
