/* lib/libs/nw4r_g3d_g3d_basic__80236688.c: CalcTexMtx_Basic__Q44nw4r3g3d6detail3dccFPQ34nw4r4math5MTX34bRCQ34nw4r3g3d6TexSrtQ44nw4r3g3d6TexSrt4Flag. Belongs to lib/libs/nw4r_g3d_g3d_basic.c, kept apart because its declarations differ from its neighbours'. */
/* 80236688 size 0x15C likely: object order, SRT flag tests */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_game -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

namespace nw4r {
namespace g3d {
namespace detail {
namespace dcc {

/* Makes the matrix that moves, turns and scales a texture, for materials that name no modelling program (Maya, XSI and
 * 3ds Max each have an order of their own). With set the matrix is written to mtx, otherwise it is multiplied onto
 * what is there. Returns false when the values change nothing; mtx is left alone then. */
bool CalcTexMtx_Basic(math::MTX34* mtx, bool set, const TexSrt& srt, TexSrt::Flag flag) {
    /* scale 1, no rotation and no offset */
    if (((static_cast<u32>(flag) >> 1) & 7) == 7) {
        return false;
    }

    f32 angle = srt.R;
    angle = (256.0f / 360.0f) * angle; /* degrees to 1/256 of a circle, the unit of the sine table */

    f32 sin, cos;
    math::SinCosFIdx(&sin, &cos, angle);

    if (set) {
        mtx->_00 = srt.Su * cos;
        mtx->_01 = -srt.Sv * sin;
        mtx->_02 = 0.0f;
        mtx->_03 = srt.Tu;

        mtx->_10 = srt.Su * sin;
        mtx->_11 = srt.Sv * cos;
        mtx->_12 = 0.0f;
        mtx->_13 = srt.Tv;

        mtx->_20 = 0.0f;
        mtx->_21 = 0.0f;
        mtx->_22 = 1.0f;
        mtx->_23 = 0.0f;
    } else {
        math::MTX34 texMtx;
        texMtx._00 = srt.Su * cos;
        texMtx._01 = -srt.Sv * sin;
        texMtx._02 = 0.0f;
        texMtx._03 = srt.Tu;

        texMtx._10 = srt.Su * sin;
        texMtx._11 = srt.Sv * cos;
        texMtx._12 = 0.0f;
        texMtx._13 = srt.Tv;

        texMtx._20 = 0.0f;
        texMtx._21 = 0.0f;
        texMtx._22 = 1.0f;
        texMtx._23 = 0.0f;

        math::MTX34Mult(mtx, &texMtx, mtx);
    }

    return true;
}

} // namespace dcc
} // namespace detail
} // namespace g3d
} // namespace nw4r
