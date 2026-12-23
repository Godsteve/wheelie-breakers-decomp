/* lib/libs/nw4r_g3d_res_g3d_resanmclr__80221100.c: GetAnmResult__Q34nw4r3g3d9ResAnmClrCFPQ34nw4r3g3d12ClrAnmResultUlf. Belongs to lib/libs/nw4r_g3d_res_g3d_resanmclr.c, kept apart because its declarations differ from its neighbours'. */
/* 80221100 size 0x16C likely: called by AnmObjMatClrRes */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_layout -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

namespace nw4r {
namespace g3d {

/* Reads the animated colours of one material at the given time. A material has several colours (material,
 * ambient and tev registers); the result says which of them are animated, and only those are filled in. */
void ResAnmClr::GetAnmResult(ClrAnmResult* pResult, u32 idx, f32 frame) const {
    const ResAnmClrMatData* pMatData = GetMatAnm(idx);
    const ResAnmClrAnmData* pAnmData = pMatData->anms;
    const ResAnmClrInfoData& rInfoData = ref().info;

    u32 flags = pMatData->flags;
    pResult->bRgbaExist = 0;

    if (flags == 0) {
        return;
    }

    f32 clippedFrame = detail::ClipFrame(rInfoData, frame);

    // Two flag bits per colour: does an animation exist, and is it a constant.
    for (int i = 0; i < ClrAnmResult::CLA_MAX;
         flags >>= ResAnmClrMatData::NUM_OF_FLAGS, i++) {

        if (!(flags & ResAnmClrMatData::FLAG_ANM_EXISTS)) {
            continue;
        }

        bool constant = flags & ResAnmClrMatData::FLAG_ANM_CONSTANT;

        pResult->bRgbaExist |= 1 << i;
        // The mask marks the channels that keep the value of the material itself.
        pResult->rgbaMask[i] = pAnmData->mask;
        pResult->rgba[i] = detail::GetResColorAnmResult(&pAnmData->color,
                                                        clippedFrame, constant);

        // Only animated colours have an entry, so the pointer moves on just for those.
        pAnmData++;
    }
}

} // namespace g3d
} // namespace nw4r
