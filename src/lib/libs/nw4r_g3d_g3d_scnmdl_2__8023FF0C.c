/* lib/libs/nw4r_g3d_g3d_scnmdl_2__8023FF0C.c: RemoveAnmObj__Q34nw4r3g3d6ScnMdlFPQ34nw4r3g3d6AnmObj. Belongs to lib/libs/nw4r_g3d_g3d_scnmdl_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8023FF0C size 0x1F8 likely: vtable 802A4238, per-material copied buffers */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_game -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

/* Based on nw4r/g3d/g3d_scnmdl.cpp of doldecomp/ogws (CC0), changed to what this game does. */

namespace nw4r {
namespace g3d {

/* Takes an animation away from the model. Returns false when the model does not have it. */
bool ScnMdl::RemoveAnmObj(AnmObj* obj) {
    if (obj == NULL) {
        return false;
    }

    if (obj == mpAnmObjShp) {
        mpAnmObjShp->G3dProc(G3DPROC_DETACH_PARENT, 0, this);
        mpAnmObjShp = NULL;

        /* The tables of this model still hold the last form of the animation. If they need not be repaired, it is
           enough to draw without them. */
        if (!(mOption & OPTION_KEEP_VTX_TABLES)) {
            mReplacement.flag |= DrawResMdlReplacement::FLAG_IGNORE_VTX_TABLES;
            return true;
        }

        /* Otherwise every copied group gets the vertices of the model file back. Groups that were never copied
           point at the model file itself. */
        if (mReplacement.vtxPosTable != NULL) {
            u32 vtxPosNum = GetResMdl().GetResVtxPosNumEntries();

            for (u32 i = 0; i < vtxPosNum; i++) {
                ResVtxPos pos = GetResMdl().GetResVtxPos(i);

                if (pos.ptr() != mReplacement.vtxPosTable[i]) {
                    pos.CopyTo(mReplacement.vtxPosTable[i]);
                }
            }
        }

        if (mReplacement.vtxNrmTable != NULL) {
            u32 vtxNrmNum = GetResMdl().GetResVtxNrmNumEntries();

            for (u32 i = 0; i < vtxNrmNum; i++) {
                ResVtxNrm nrm = GetResMdl().GetResVtxNrm(i);

                if (nrm.ptr() != mReplacement.vtxNrmTable[i]) {
                    nrm.CopyTo(mReplacement.vtxNrmTable[i]);
                }
            }
        }

        if (mReplacement.vtxClrTable != NULL) {
            u32 vtxClrNum = GetResMdl().GetResVtxClrNumEntries();

            for (u32 i = 0; i < vtxClrNum; i++) {
                ResVtxClr clr = GetResMdl().GetResVtxClr(i);

                if (clr.ptr() != mReplacement.vtxClrTable[i]) {
                    clr.CopyTo(mReplacement.vtxClrTable[i]);
                }
            }
        }

        return true;
    }

    return ScnMdlSimple::RemoveAnmObj(obj);
}

} // namespace g3d
} // namespace nw4r
