/* lib/libs/nw4r_g3d_res_g3d_resnode_2__80220CA4.c: SetTranslate__Q34nw4r3g3d7ResNodeFfff. Belongs to lib/libs/nw4r_g3d_res_g3d_resnode_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80220CA4 size 0x88 guess: sets flag 2 when all zero */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_layout -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

namespace nw4r {
namespace g3d {

/* Moves the node. The flags of the node say which parts of its transformation are neutral, so that the
 * calculation of the world matrices can leave them out; they are kept up to date here. */
void ResNode::SetTranslate(f32 x, f32 y, f32 z) {
    if (!IsValid()) {
        return;
    }

    ResNodeData& r = ref();

    if (0.0f == x && 0.0f == y && 0.0f == z) {
        r.flags |= ResNodeData::FLAG_TRANS_ZERO;
    } else {
        r.flags &= ~ResNodeData::FLAG_TRANS_ZERO;
    }

    // Without movement, rotation and scaling the whole matrix is the identity.
    if ((r.flags & ResNodeData::FLAG_TRANS_ZERO) && (r.flags & ResNodeData::FLAG_ROT_ZERO) &&
        (r.flags & ResNodeData::FLAG_SCALE_ONE)) {
        r.flags |= ResNodeData::FLAG_IDENTITY;
    } else {
        r.flags &= ~ResNodeData::FLAG_IDENTITY;
    }

    r.translate.x = x;
    r.translate.y = y;
    r.translate.z = z;
}

} // namespace g3d
} // namespace nw4r
