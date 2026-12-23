/* lib/libs/nw4r_g3d_g3d_basic__802367E4.c: CalcWorldMtx_Basic__Q44nw4r3g3d6detail3dccFPQ34nw4r4math5MTX34PQ34nw4r4math4VEC3PCQ34nw4r4math5MTX34PCQ34nw4r4math4VEC3UlPCQ34nw4r3g3d12ChrAnmResult. Belongs to lib/libs/nw4r_g3d_g3d_basic.c, kept apart because its declarations differ from its neighbours'. */
/* 802367E4 size 0x168 likely: object order, SRT flag tests */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_game -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

/* Based on nw4r/g3d/g3d_basic.cpp of doldecomp/ogws (CC0), changed to what this game does. */

namespace nw4r {
namespace g3d {
namespace detail {
namespace dcc {

/* Calculates the world matrix of a node from that of its parent and the node's animated pose, by the plain rule:
 * the parent's scale also stretches everything below it.
 *
 *     world = parentWorld * parentScale * pose
 *
 * The node's own scale is not part of the matrix. It is handed on in outScale, for the node's children and for
 * the matrix the vertices use in the end. The attribute bits say what is known about a matrix (scale is 1, scale
 * is the same in all directions); with them multiplications that would change nothing are left out. */
u32 CalcWorldMtx_Basic(math::MTX34* outWorld, math::VEC3* outScale, const math::MTX34* parentWorld,
                       const math::VEC3* parentScale, u32 parentAttr, const ChrAnmResult* pose) {
    u32 flags = pose->flags;
    u32 attr = parentAttr;

    if ((flags & ChrAnmResult::FLAG_MTX_IDENT) || (flags & ChrAnmResult::FLAG_ROT_TRANS_ZERO)) {
        /* The node stands exactly where its parent does. */
        if (WorldMtxAttr::IsScaleOne(parentAttr)) {
            math::MTX34Copy(outWorld, parentWorld);
        } else {
            math::MTX34Scale(outWorld, parentWorld, parentScale);
        }
    } else if (flags & ChrAnmResult::FLAG_ROT_ZERO) {
        /* The node is only moved. */
        if (WorldMtxAttr::IsScaleOne(parentAttr)) {
            math::VEC3 trans(pose->rt._03, pose->rt._13, pose->rt._23);
            math::MTX34Trans(outWorld, parentWorld, &trans);
        } else {
            math::MTX34 scaledPose;
            math::MTX34Scale(&scaledPose, parentScale, &pose->rt);
            math::MTX34Mult(outWorld, parentWorld, &scaledPose);
        }
    } else if (WorldMtxAttr::IsScaleOne(parentAttr)) {
        math::MTX34Mult(outWorld, parentWorld, &pose->rt);
    } else {
        math::MTX34Scale(outWorld, parentWorld, parentScale);
        math::MTX34Mult(outWorld, outWorld, &pose->rt);
    }

    if (flags & ChrAnmResult::FLAG_SCALE_ONE) {
        attr = WorldMtxAttr::AnmScaleOne(attr);
        outScale->x = outScale->y = outScale->z = 1.0f;
    } else {
        attr = WorldMtxAttr::AnmNotScaleOne(attr);
        *outScale = pose->s;
    }

    if (flags & ChrAnmResult::FLAG_SCALE_UNIFORM) {
        attr = WorldMtxAttr::AnmScaleUniform(attr);
    } else {
        attr = WorldMtxAttr::AnmNotScaleUniform(attr);
    }
    return attr;
}

} // namespace dcc
} // namespace detail
} // namespace g3d
} // namespace nw4r
