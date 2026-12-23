#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

struct MTX34;
struct TexSrt;

extern "C" {
bool CalcTexMtx_Basic__Q44nw4r3g3d6detail3dccFPQ34nw4r4math5MTX34bRCQ34nw4r3g3d6TexSrtQ44nw4r3g3d6TexSrt4Flag(MTX34 *mtx, bool set,
                                                                                                    const TexSrt *srt, int flag);
void PSMTXIdentity(MTX34 *mtx);
}

/* when the transform changes nothing, the matrix is only written if "set" is true */
extern "C" void CalcTexMtx__Q24nw4r3g3dFPQ34nw4r4math5MTX34bRCQ34nw4r3g3d6TexSrtQ44nw4r3g3d6TexSrt4Flag(MTX34 *mtx, bool set,
                                                                                               const TexSrt *srt, int flag) {
    bool isIdentity = !CalcTexMtx_Basic__Q44nw4r3g3d6detail3dccFPQ34nw4r4math5MTX34bRCQ34nw4r3g3d6TexSrtQ44nw4r3g3d6TexSrt4Flag(mtx, set, srt, flag);

    if (isIdentity && set) {
        PSMTXIdentity(mtx);
    }
}

#pragma cplusplus reset
