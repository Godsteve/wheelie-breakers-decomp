/* lib/libs/nw4r_g3d_res_g3d_resanmvis__80220FE0.c: GetAnmResult__Q34nw4r3g3d9ResAnmVisCFUlf. Belongs to lib/libs/nw4r_g3d_res_g3d_resanmvis.c, kept apart because its declarations differ from its neighbours'. */
/* 80220FE0 size 0x120 likely: called by AnmObjVisRes GetResult */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_layout -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

namespace nw4r {
namespace g3d {

/* Tells whether a node is visible at the given time of a visibility animation. */
bool ResAnmVis::GetAnmResult(u32 idx, f32 frame) const {
    const ResAnmVisAnmData* pAnmData = GetNodeAnm(idx);
    const ResAnmVisInfoData& rInfoData = ref().info;

    // A node that never changes stores its state as one flag instead of a bit per frame.
    if (pAnmData->flags & ResAnmVisAnmData::FLAG_CONST) {
        return pAnmData->flags & ResAnmVisAnmData::FLAG_ENABLE;
    }

    // The bits exist for whole frames only, so the time is limited to the animation and rounded
    // down.
    f32 fClippedFrame = detail::ClipFrame(rInfoData, frame);
    int iClippedFrame = static_cast<int>(math::FFloor(fClippedFrame));

    return detail::GetResBoolAnmFramesResult(&pAnmData->visibility,
                                             iClippedFrame);
}

} // namespace g3d
} // namespace nw4r
