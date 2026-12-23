/* lib/libs/nw4r_g3d_res_g3d_resanmtexpat__8022126C/g3d_resanmtexpat.cpp. Whole file, kept in src_hand/units/g3d_resanmtexpat.cpp */
/* wb-unit: 8022126C 8022126C */
/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_layout -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
/* wb-raw: the name of this function contains the name of the file, because it is only visible inside it */
#include "libs/ogws/include/types.h"
#include <nw4r/g3d.h>

namespace nw4r {
namespace g3d {
namespace {

/* Finds the key of a texture pattern animation that is active at the given time: the last one that does not lie in
 * the future. Before the first key and after the last one the nearest key holds.
 * Adapted from libs/ogws (doldecomp/ogws, CC0). */
__declspec(force_export) const ResAnmTexPatFrmData* SearchFrame(
    const ResAnmTexPatAnmData* pAnmData, f32 frame) {
    const ResAnmTexPatFrmData& rFirst = pAnmData->frameValues[0];
    const ResAnmTexPatFrmData& rLast =
        pAnmData->frameValues[pAnmData->numFrameValues - 1];

    if (frame <= rFirst.frame) {
        return &rFirst;
    }

    if (rLast.frame <= frame) {
        return &rLast;
    }

    // If the keys were spread evenly the wanted one would be here; walk on from there.
    f32 frameOffset = frame - rFirst.frame;
    f32 numKeyFrame = math::U16ToF32(pAnmData->numFrameValues);

    f32 fEstimate = frameOffset * numKeyFrame * pAnmData->invKeyFrameRange;
    u16 iEstimate = math::F32ToU16(fEstimate);

    const ResAnmTexPatFrmData* pFrmData = &pAnmData->frameValues[iEstimate];

    if (frame < pFrmData->frame) {
        do {
            pFrmData--;
        } while (frame < pFrmData->frame);
    } else {
        do {
            pFrmData++;
        } while (pFrmData->frame <= frame);

        pFrmData--;
    }

    return pFrmData;
}

} // namespace
} // namespace g3d
} // namespace nw4r
