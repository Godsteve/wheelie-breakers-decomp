/* lib/libs/nw4r_g3d_res_g3d_resnode__802209A0.c: PatchChrAnmResult__Q34nw4r3g3d7ResNodeCFPQ34nw4r3g3d12ChrAnmResult. Belongs to lib/libs/nw4r_g3d_res_g3d_resnode.c, kept apart because its declarations differ from its neighbours'. */
/* 802209A0 size 0x19C likely: fills SRT missing from the animation */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_layout -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

namespace nw4r {
namespace g3d {

/* Replaces the parts of an animation result that the animation leaves to the model (the three PATCH flags) by
 * the node's own scale, rotation and translation, and corrects the flags for neutral parts. */
void ResNode::PatchChrAnmResult(ChrAnmResult* pResult) const {
    if (!IsValid()) {
        return;
    }

    const ResNodeData& r = ref();
    u32 flags = pResult->flags;

    if (flags & ChrAnmResult::FLAG_PATCH_SCALE) {
        if (r.flags & ResNodeData::FLAG_SCALE_ONE) {
            flags |= ChrAnmResult::FLAG_SCALE_ONE | ChrAnmResult::FLAG_SCALE_UNIFORM;
            pResult->s.x = pResult->s.y = pResult->s.z = 1.0f;
        } else {
            if (r.flags & ResNodeData::FLAG_SCALE_UNIFORM) {
                flags |= ChrAnmResult::FLAG_SCALE_UNIFORM;
            } else {
                flags &= ~ChrAnmResult::FLAG_SCALE_UNIFORM;
            }

            flags &= ~(ChrAnmResult::FLAG_SCALE_ONE | ChrAnmResult::FLAG_MTX_IDENT);
            pResult->s.x = r.scale.x;
            pResult->s.y = r.scale.y;
            pResult->s.z = r.scale.z;
        }
    }

    if (flags & ChrAnmResult::FLAG_PATCH_ROT) {
        // Rotation and translation share one matrix, and the rotation functions clear the translation.
        math::VEC3 translate(pResult->rt._03, pResult->rt._13, pResult->rt._23);

        if (r.flags & ResNodeData::FLAG_ROT_ZERO) {
            math::MTX34Identity(&pResult->rt);
            flags |= ChrAnmResult::FLAG_ROT_ZERO;
        } else {
            math::MTX34RotXYZDeg(&pResult->rt, r.rot.x, r.rot.y, r.rot.z);
            flags &= ~(ChrAnmResult::FLAG_ROT_ZERO | ChrAnmResult::FLAG_ROT_TRANS_ZERO |
                       ChrAnmResult::FLAG_MTX_IDENT);
        }

        flags |= ChrAnmResult::FLAG_ROT_RAW_FMT;
        pResult->rt._03 = translate.x;
        pResult->rt._13 = translate.y;
        pResult->rt._23 = translate.z;
    }

    if (flags & ChrAnmResult::FLAG_PATCH_TRANS) {
        if (r.flags & ResNodeData::FLAG_TRANS_ZERO) {
            flags |= ChrAnmResult::FLAG_TRANS_ZERO;
            pResult->rt._03 = pResult->rt._13 = pResult->rt._23 = 0.0f;
        } else {
            flags &= ~(ChrAnmResult::FLAG_TRANS_ZERO | ChrAnmResult::FLAG_ROT_TRANS_ZERO |
                       ChrAnmResult::FLAG_MTX_IDENT);
            pResult->rt._03 = r.translate.x;
            pResult->rt._13 = r.translate.y;
            pResult->rt._23 = r.translate.z;
        }
    }

    // Two or three neutral parts together have flags of their own.
    if ((flags & ChrAnmResult::FLAG_ROT_ZERO) && (flags & ChrAnmResult::FLAG_TRANS_ZERO)) {
        flags |= ChrAnmResult::FLAG_ROT_TRANS_ZERO;

        if (flags & ChrAnmResult::FLAG_SCALE_ONE) {
            flags |= ChrAnmResult::FLAG_MTX_IDENT;
        }
    }

    pResult->flags = flags & ~(ChrAnmResult::FLAG_PATCH_SCALE | ChrAnmResult::FLAG_PATCH_ROT |
                               ChrAnmResult::FLAG_PATCH_TRANS);
}

} // namespace g3d
} // namespace nw4r
