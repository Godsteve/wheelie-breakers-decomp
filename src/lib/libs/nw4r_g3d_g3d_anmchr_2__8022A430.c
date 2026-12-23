/* lib/libs/nw4r_g3d_g3d_anmchr_2__8022A430.c: SetWeight__Q34nw4r3g3d14AnmObjChrBlendFif. Belongs to lib/libs/nw4r_g3d_g3d_anmchr_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8022A430 size 0x10 likely: type string AnmObjChrBlend, vtable 802A3EA0 slot order */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_layout -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

namespace nw4r {
namespace g3d {

/* Sets how strongly one of the blended animations takes part. */
void AnmObjChrBlend::SetWeight(int idx, f32 weight) {
    mpWeightArray[idx] = weight;
}

} // namespace g3d
} // namespace nw4r
