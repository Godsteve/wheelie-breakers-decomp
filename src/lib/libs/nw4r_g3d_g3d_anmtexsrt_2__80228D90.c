/* lib/libs/nw4r_g3d_g3d_anmtexsrt_2__80228D90.c: ApplyTexSrtAnmResult__Q24nw4r3g3dFQ34nw4r3g3d9ResTexSrtQ34nw4r3g3d20ResMatIndMtxAndScalePCQ34nw4r3g3d15TexSrtAnmResult. Belongs to lib/libs/nw4r_g3d_g3d_anmtexsrt_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80228D90 size 0x1AC likely: writes ResTexSrt and indirect matrices */
#include "wb/libs.h"

void GXSetIndTexMtx(s32 arg0, void *arg1, s32 arg2);
/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_layout -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

namespace nw4r {
namespace g3d {

/* Version without a matrix convention: just scale, rotation and translation. */
void CalcTexMtx(math::MTX34* pMtx, bool set, const TexSrt& rSrt, TexSrt::Flag flag);

/* Copies the animated texture transformations of a material into its data, the indirect ones included. An
 * indirect matrix has only small numbers with a common exponent, so its largest element decides the scale. */
void ApplyTexSrtAnmResult(ResTexSrt srt, ResMatIndMtxAndScale ind,
                          const TexSrtAnmResult* pResult) {
    ApplyTexSrtAnmResult(srt, pResult);

    u32 flags = pResult->indFlags;

    for (int i = TexSrtAnmResult::NUM_OF_MAT_TEX_MTX; flags != 0;
         i++, flags >>= TexSrt::NUM_OF_FLAGS) {
        if (!(flags & 1)) {
            continue;
        }

        math::MTX34 mtx;

        CalcTexMtx(&mtx, true, pResult->srt[i],
                   static_cast<TexSrt::Flag>(flags & TexSrt::FLAGSET_IDENTITY));

        s8 scaleExp;

        // Not zero, so that the exponent of an empty matrix is defined too.
        f32 maxElem = 0.000000000000000001f;
        maxElem = ut::Max(maxElem, math::FAbs(mtx._00));
        maxElem = ut::Max(maxElem, math::FAbs(mtx._01));
        maxElem = ut::Max(maxElem, math::FAbs(mtx._03));
        maxElem = ut::Max(maxElem, math::FAbs(mtx._10));
        maxElem = ut::Max(maxElem, math::FAbs(mtx._11));
        maxElem = ut::Max(maxElem, math::FAbs(mtx._13));

        scaleExp = static_cast<s8>(math::FGetExpPart(maxElem) + 1);
        f32 invScale = std::ldexpf(1.0f, -scaleExp);

        mtx._00 *= invScale;
        mtx._01 *= invScale;
        // The indirect matrix has three columns; the movement takes the third one.
        mtx._02 = mtx._03 * invScale;
        mtx._10 *= invScale;
        mtx._11 *= invScale;
        mtx._12 = mtx._13 * invScale;

        // The hardware numbers these matrices from 1.
        GXIndTexMtxID id = static_cast<GXIndTexMtxID>(
            i - TexSrtAnmResult::NUM_OF_MAT_TEX_MTX + 1);

        ind.GXSetIndTexMtx(id, mtx, scaleExp);
    }
}

} // namespace g3d
} // namespace nw4r
