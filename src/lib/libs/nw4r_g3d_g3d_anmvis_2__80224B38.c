/* lib/libs/nw4r_g3d_g3d_anmvis_2__80224B38.c: UpdateFrame__Q34nw4r3g3d12AnmObjVisResFv. Belongs to lib/libs/nw4r_g3d_g3d_anmvis_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80224B38 size 0x84 likely: type string AnmObjVisRes, vtable 802A3A60 slot order */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_layout -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

namespace nw4r {
namespace g3d {

/* Moves the animation on by one frame. A stopped animation has nothing to do; otherwise the stored results
 * are marked as out of date. */
void AnmObjVisRes::UpdateFrame() {
    if (GetRate() != 0.0f) {
        UpdateFrm();
        G3dProc(G3DPROC_UPDATEFRAME, 0, NULL);
    }
}

} // namespace g3d
} // namespace nw4r
