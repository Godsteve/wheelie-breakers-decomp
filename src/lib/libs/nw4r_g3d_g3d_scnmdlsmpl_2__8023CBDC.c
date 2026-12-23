/* lib/libs/nw4r_g3d_g3d_scnmdlsmpl_2__8023CBDC.c: GetScnMtxPos__Q34nw4r3g3d12ScnMdlSimpleCFPQ34nw4r4math5MTX34Q44nw4r3g3d6ScnObj13ScnObjMtxTypeUl. Belongs to lib/libs/nw4r_g3d_g3d_scnmdlsmpl_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8023CBDC size 0xE4 likely: vtable 802A41F0, object order */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_game -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

/* Based on nw4r/g3d/g3d_scnmdlsmpl.cpp of doldecomp/ogws (CC0), changed to what this game does. */

namespace nw4r {
namespace g3d {

/* A model can keep several copies of its view matrices, so that a new frame does not overwrite the ones of the
   frame before. This finds the copy of the current frame. */
inline const math::MTX34* ScnMdlSimple::GetViewPosMtxArray() const {
    u8* base = reinterpret_cast<u8*>(mpViewPosMtxArray);
    return reinterpret_cast<math::MTX34*>(base + mCurView * align32(mNumViewMtx * sizeof(math::MTX34)));
}

/* Gives the matrix of one node, either in the world or as seen from the camera.
   Returns false when the model has no such node, or for the matrix types that only exist for the whole model. */
bool ScnMdlSimple::GetScnMtxPos(math::MTX34* outMtx, ScnObjMtxType type, u32 nodeIdx) const {
    if (outMtx != NULL) {
        ResNode node = GetResMdl().GetResNode(nodeIdx);

        if (node.IsValid()) {
            u32 mtxID = node.GetMtxID();

            switch (type) {
            case MTX_WORLD:
                math::MTX34Copy(outMtx, &mpWorldMtxArray[mtxID]);
                return true;

            case MTX_VIEW:
                math::MTX34Copy(outMtx, &GetViewPosMtxArray()[mtxID]);
                return true;
            }
        }
    }
    return false;
}

} // namespace g3d
} // namespace nw4r
