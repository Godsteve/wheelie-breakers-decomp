/* lib/libs/nw4r_g3d_res_g3d_resmat_3__8021F738.c: GXGetIndTexMtx__Q34nw4r3g3d20ResMatIndMtxAndScaleCF14_GXIndTexMtxIDPQ34nw4r4math5MTX34PSc. Belongs to lib/libs/nw4r_g3d_res_g3d_resmat_3.c, kept apart because its declarations differ from its neighbours'. */
/* 8021F738 size 0x1F0 likely: sub-resource size, DC / copy / BP register pattern */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_layout -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

namespace nw4r {
namespace g3d {

/* A number of 11 bits with sign, 10 of them behind the point, as the indirect texture unit stores it. */
#define IND_MTX_ELEMENT(reg, shift) \
    ((1.0f / 1024.0f) * static_cast<f32>(static_cast<int>(((reg) >> (shift) & 0x7FF) << 21) >> 21))

/* Reads one of the three indirect texture matrices back from the material's prepared display list. The list holds
 * three register writes per matrix; each carries one column and two bits of the common exponent.
 * Either result can be left out with NULL. Returns false when the material does not use the matrix. */
bool ResMatIndMtxAndScale::GXGetIndTexMtx(GXIndTexMtxID id, math::MTX34* pMtx, s8* pScaleExp) const {
    const u8* pCmd;
    const ResIndMtxAndScaleDL& r = ref();

    switch (id) {
    case GX_ITM_0: {
        pCmd = r.dl.indTexMtx0;
        break;
    }

    case GX_ITM_1: {
        pCmd = r.dl.indTexMtx1;
        break;
    }

    case GX_ITM_2: {
        pCmd = r.dl.indTexMtx2;
        break;
    }

    default: {
        return false;
    }
    }

    // An unused matrix is filled with "no operation" commands.
    if (pCmd[0] == 0) {
        return false;
    }

    u32 regA;
    detail::ResReadBPCmd(&pCmd[GX_BP_CMD_SZ * 0], &regA);

    u32 regB;
    detail::ResReadBPCmd(&pCmd[GX_BP_CMD_SZ * 1], &regB);

    u32 regC;
    detail::ResReadBPCmd(&pCmd[GX_BP_CMD_SZ * 2], &regC);

    u32 scaleExp = (regA >> GX_BP_INDMTXA_EXP_SHIFT & GX_BP_INDMTXA_EXP_LMASK) << 0 |
                   (regB >> GX_BP_INDMTXB_EXP_SHIFT & GX_BP_INDMTXB_EXP_LMASK) << 2 |
                   (regC >> GX_BP_INDMTXC_EXP_SHIFT & GX_BP_INDMTXC_EXP_LMASK) << 4;

    if (pScaleExp != NULL) {
        // The hardware stores the exponent with 17 added, so that it is never negative.
        *pScaleExp = static_cast<s8>(scaleExp - 17);
    }

    if (pMtx != NULL) {
        pMtx->_00 = IND_MTX_ELEMENT(regA, GX_BP_INDMTXA_M00_SHIFT);
        pMtx->_01 = IND_MTX_ELEMENT(regB, GX_BP_INDMTXB_M01_SHIFT);
        pMtx->_02 = IND_MTX_ELEMENT(regC, GX_BP_INDMTXC_M02_SHIFT);
        pMtx->_03 = 0.0f;

        pMtx->_10 = IND_MTX_ELEMENT(regA, GX_BP_INDMTXA_M10_SHIFT);
        pMtx->_11 = IND_MTX_ELEMENT(regB, GX_BP_INDMTXB_M11_SHIFT);
        pMtx->_12 = IND_MTX_ELEMENT(regC, GX_BP_INDMTXC_M12_SHIFT);
        pMtx->_13 = 0.0f;

        pMtx->_20 = 0.0f;
        pMtx->_21 = 0.0f;
        pMtx->_22 = 1.0f;
        pMtx->_23 = 0.0f;
    }

    return true;
}

} // namespace g3d
} // namespace nw4r
