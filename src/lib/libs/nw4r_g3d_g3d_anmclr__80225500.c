/* lib/libs/nw4r_g3d_g3d_anmclr__80225500.c: GetUpdateRate__Q34nw4r3g3d16AnmObjMatClrNodeCFv. Belongs to lib/libs/nw4r_g3d_g3d_anmclr.c, kept apart because its declarations differ from its neighbours'. */
/* 80225500 size 0x54 likely: type string AnmObjMatClrNode, vtable 802A3B78 slot order */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_layout -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

namespace nw4r {
namespace g3d {

/* Returns the playing speed of the first animation in the group, or normal speed when the group is empty. */
f32 AnmObjMatClrNode::GetUpdateRate() const {
    for (int i = 0; i < mChildrenArraySize; i++) {
        if (mpChildrenArray[i] != NULL) {
            return mpChildrenArray[i]->GetUpdateRate();
        }
    }

    return 1.0f;
}

} // namespace g3d
} // namespace nw4r
