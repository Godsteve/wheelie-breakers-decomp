/* lib/libs/nw4r_g3d_res_g3d_resanmscn__802233CC.c: GetAnmResult__Q34nw4r3g3d14ResAnmAmbLightCFPQ34nw4r3g3d17AmbLightAnmResultf. Belongs to lib/libs/nw4r_g3d_res_g3d_resanmscn.c, kept apart because its declarations differ from its neighbours'. */
/* 802233CC size 0xD0 likely: used after GetResAnmAmbLight */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_layout -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

namespace nw4r {
namespace g3d {

/* Reads an animated ambient light at the given time: its colour, and which parts of it are switched on. */
void ResAnmAmbLight::GetAnmResult(AmbLightAnmResult* pResult, f32 frame) const {
    const ResAnmAmbLightData& r = ref();

    u32 flags = r.flags;
    bool constant = (flags & ResAnmAmbLightData::FLAG_CONST) != 0;

    // The length and the play mode belong to the scene animation that contains this light.
    const ResAnmScnInfoData& rInfoData =
        ofs_to_ptr<ResAnmScnData>(r.toResAnmScnData)->info;

    f32 clippedFrame = detail::ClipFrame(rInfoData, frame);

    pResult->flags = flags & (AmbLightAnmResult::FLAG_COLOR_ENABLE |
                              AmbLightAnmResult::FLAG_ALPHA_ENABLE);

    pResult->color =
        detail::GetResColorAnmResult(&r.color, clippedFrame, constant);
}

} // namespace g3d
} // namespace nw4r
